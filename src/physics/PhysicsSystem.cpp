#include "PhysicsSystem.h"


namespace Core::Physics
{
using namespace DirectX;

// Công thức: dq/dt = 0.5 * w * q
inline static XMVECTOR CalculateSpin(XMVECTOR orientation, XMVECTOR angularVelocity)
{
    XMVECTOR w = XMVectorSetW(angularVelocity, 0.0f);
    XMVECTOR spin = XMQuaternionMultiply(w, orientation);
    return XMVectorScale(spin, 0.5f);
}


// -------------------------------------------------------------------------

PhysicsSystem::PhysicsSystem(const PhysicsSettings& settings)
    : m_settings(settings)
{
}

PhysicsSystem::~PhysicsSystem()
{
    OnRuntimeStop();
}

void PhysicsSystem::OnRuntimeStart()
{
    m_accumulator = 0.0f;
    // Reset forces hoặc state nếu cần
}

void PhysicsSystem::OnRuntimeStop()
{
    m_bodies.clear();
}

RigidBody* PhysicsSystem::CreateBody(const RigidBodySpecification& spec)
{
    auto body = CreateScope<RigidBody>(spec);
    RigidBody* ptr = body.get();
    m_bodies.push_back(std::move(body));
    return ptr;
}

void PhysicsSystem::DestroyBody(RigidBody* body)
{
    auto it = std::remove_if(m_bodies.begin(), m_bodies.end(), 
        [body](const Scope<RigidBody>& ptr) { return ptr.get() == body; });
    
    if (it != m_bodies.end())
    {
        m_bodies.erase(it, m_bodies.end());
    }
}

void PhysicsSystem::Simulate(float dt)
{
#ifdef DEBUG
    ClearDebugData();
#endif
    // Chống spiral of death (khi game lag quá nặng, dt quá lớn)
    if (dt > 0.25f) dt = 0.25f;

    m_accumulator += dt;

    while (m_accumulator >= m_settings.FixedTimeStep)
    {
        float fixedDt = m_settings.FixedTimeStep;
        
        for (auto& body : m_bodies)
        {
            if (body->GetType() == BodyType::Dynamic)
            {

                CORE_TRACE(body->GetTotalEnergy());
                // CORE_TRACE(XMVectorGetX(XMVector3Length(body->m_state.LinearVelocity)));
                // CORE_TRACE(XMVectorGetX(XMVector3Length(body->m_state.AngularVelocity)));
#ifdef DEBUG

                {
                    XMFLOAT3 pos, li, ang;
                    XMStoreFloat3(&pos, body->m_state.Position);
                    XMStoreFloat3(&li, body->m_state.LinearVelocity);
                    XMStoreFloat3(&ang, body->m_state.AngularVelocity);
                    m_velocityDebugData.emplace_back(pos, li, ang);
                }

#endif
                // F = m * g
                XMVECTOR gravityForce = XMVectorScale(
                    XMLoadFloat3(&m_settings.Gravity), 
                    1.0f / body->GetInvMass()
                );
                body->ApplyForce(gravityForce);
            }
        }

        DetectCollisions();

        // Semi-Implicit Euler (Symplectic Euler)
        // Quy trình chuẩn:
        // 1. Update Velocity (v += a * dt)
        // 2. Update Position (p += v_new * dt) -> Dùng vận tốc MỚI để tính vị trí
        IntegrateVelocity(fixedDt);
        SolveConstraints(1.0f / fixedDt);
        IntergratePosition(fixedDt);

        for (auto& body : m_bodies)
        {
            body->m_state.SplitLinearVelocity = DirectX::XMVectorZero();
            body->m_state.SplitAngularVelocity = DirectX::XMVectorZero();
            body->m_forceAccum = DirectX::XMVectorZero();
            body->m_torqueAccum = DirectX::XMVectorZero();
            
            body->UpdateInertiaTensor();
            body->UpdateGeometry();
        }

        m_accumulator -= fixedDt;
        CORE_TRACE("\n");
    }
}

void PhysicsSystem::IntegrateVelocity(float fixedDt)
{
    XMVECTOR vDt = DirectX::XMVectorReplicate(fixedDt);

    for (auto& body : m_bodies)
    {
        if (body->GetType() != BodyType::Dynamic) continue;

        PhysicsState& state = body->m_state;
        
        // ---------------------------------------------------------
        // 1. INTEGRATE LINEAR VELOCITY
        // v2 = v1 + (F * invM) * dt
        // ---------------------------------------------------------
        float invMass = body->GetInvMass();
        if (invMass > 0.0f)
        {
            XMVECTOR linearAccel = DirectX::XMVectorScale(body->m_forceAccum, invMass);
            state.LinearVelocity = DirectX::XMVectorMultiplyAdd(linearAccel, vDt, state.LinearVelocity);
        }

        // ---------------------------------------------------------
        // 2. INTEGRATE ANGULAR VELOCITY
        // w2 = w1 + (I^-1 * T) * dt
        // ---------------------------------------------------------
        {
            XMMATRIX invInertiaWorld = body->GetInvInertiaWorld();
            XMVECTOR angularAccel = DirectX::XMVector3TransformNormal(body->m_torqueAccum, invInertiaWorld);
            state.AngularVelocity = DirectX::XMVectorMultiplyAdd(angularAccel, vDt, state.AngularVelocity);
        }
        
        // ---------------------------------------------------------
        // 3. DAMPING
        // ---------------------------------------------------------
        state.LinearVelocity = DirectX::XMVectorScale(state.LinearVelocity, 1.0f / (1.0f + 0.125f * fixedDt));
        state.AngularVelocity = DirectX::XMVectorScale(state.AngularVelocity, 1.0f / (1.0f + 0.25f * fixedDt));
    }
}

void PhysicsSystem::IntergratePosition(float fixedDt)
{
    XMVECTOR vDt = DirectX::XMVectorReplicate(fixedDt);

    for (auto& body : m_bodies)
    {
        if (body->GetType() != BodyType::Dynamic) continue;

        PhysicsState& state = body->m_state;
        // ---------------------------------------------------------
        // 4. INTEGRATE POSITION (Using NEW Velocity)
        // p2 = p1 + v2 * dt
        // ---------------------------------------------------------
        state.Position = DirectX::XMVectorMultiplyAdd(state.LinearVelocity + state.SplitLinearVelocity, vDt, state.Position);

        // ---------------------------------------------------------
        // 5. INTEGRATE ORIENTATION
        // q2 = q1 + (0.5 * w * q1) * dt
        // ---------------------------------------------------------
        XMVECTOR spin = CalculateSpin(state.Orientation, state.AngularVelocity + state.SplitAngularVelocity);
        state.Orientation = DirectX::XMVectorMultiplyAdd(spin, vDt, state.Orientation);
        state.Orientation = DirectX::XMQuaternionNormalize(state.Orientation);
    }
}

void PhysicsSystem::DetectCollisions()
{
    // Broadphase collision detection
    std::vector<std::pair<RigidBody*, RigidBody*>> potentialPairs;
    for (int i = 0; i < int(m_bodies.size()); i++)
    {
        for (int j = 0; j < i; j++)
        {
            auto A = m_bodies[i].get();
            auto B = m_bodies[j].get();
            if (A > B) std::swap(A, B);

            if (A->GetType() == BodyType::Static && B->GetType() == BodyType::Static) continue;

            if (AABB::Intersect(A->m_aabb, B->m_aabb))
            {
                potentialPairs.emplace_back(A, B);
            }
            else
            {
                m_contactManifolds.erase({A, B, {}});
            }
        }
    }

    auto AddManifold = [this](ContactManifold& newManifold) -> void
    {
        if (newManifold.Contacts.size() > 4) 
        {
        // 1. P0: Điểm sâu nhất (Deepest)
            auto it0 = std::ranges::max_element(newManifold.Contacts, {}, 
                [](const Contact& c) { return c.Penetration; });
            Contact p0 = *it0;

            // 2. P1: Điểm xa P0 nhất (Furthest from P0)
            auto it1 = std::ranges::max_element(newManifold.Contacts, {}, 
                [&](const Contact& c) { return XMVectorGetX(XMVector3LengthSq(c.Position - p0.Position)); });
            Contact p1 = *it1;

            // 3. P2: Điểm tạo Tam giác diện tích lớn nhất với P0, P1
            // Diện tích ~ độ dài tích có hướng: |(P1-P0) x (P2-P0)|
            auto it2 = std::ranges::max_element(newManifold.Contacts, {}, 
                [&](const Contact& c) {
                    XMVECTOR edge = p1.Position - p0.Position;
                    XMVECTOR toPoint = c.Position - p0.Position;
                    return XMVectorGetX(XMVector3LengthSq(XMVector3Cross(edge, toPoint)));
                });
            Contact p2 = *it2;

            // 4. P3: Điểm giúp Tứ giác mở rộng nhất (Xa nhất so với P0-P2 hoặc P1-P2?)
            // Cách đơn giản và hiệu quả nhất: Tìm điểm xa nhất so với tam giác P0-P1-P2 
            // (hoặc đơn giản là xa nhất so với tâm hình học của 3 điểm trên)
            XMVECTOR centroid = (p0.Position + p1.Position + p2.Position) / 3.0f;
            auto it3 = std::ranges::max_element(newManifold.Contacts, {}, 
                [&](const Contact& c) {
                    return XMVectorGetX(XMVector3LengthSq(c.Position - centroid));
                });
            Contact p3 = *it3;

            // Gán lại vào Manifold
            newManifold.Contacts.clear();
            newManifold.Contacts.push_back(p0);
            newManifold.Contacts.push_back(p1);
            newManifold.Contacts.push_back(p2);
            if (p3.Id.Key != p0.Id.Key && p3.Id.Key != p1.Id.Key && p3.Id.Key != p2.Id.Key) {
                newManifold.Contacts.push_back(p3);
            }
        }
        
        // 1. Tìm Manifold cũ trong Set (O(logN))
        auto it = m_contactManifolds.find(newManifold);
        if (it != m_contactManifolds.end())
        {
            // 2. Trích xuất dữ liệu cũ để Warm Start
            ContactManifold oldManifold = *it; // Copy ra
            
            // 3. Match Contacts: O(N*M) - Rất nhỏ vì N,M <= 4
            for (auto& newCp : newManifold.Contacts)
            {
                for (const auto& oldCp : oldManifold.Contacts)
                {
                    if (newCp.Id.Key == oldCp.Id.Key/*  && XMVectorGetX(XMVector3LengthEst(newCp.Position - oldCp.Position)) <= 0.03f */)
                    {
                        // Kế thừa Accumulated Impulse
                        newCp.NormalImpulseAccum   = oldCp.NormalImpulseAccum;
                        newCp.Tangent1ImpulseAccum = oldCp.Tangent1ImpulseAccum;
                        newCp.Tangent2ImpulseAccum = oldCp.Tangent2ImpulseAccum;
                        break;
                    }
                }
            }

            // 4. Xóa cũ, Thêm mới (std::set update pattern)
            m_contactManifolds.erase(it);
        }

        // 5. Insert Manifold mới (đã warm start)
        m_contactManifolds.insert(newManifold);
    };

    // Narrowphase collision detection
    // Narrowphase: Box vs Box (Production Grade SAT with Feature IDs)
    auto BoxBoxCollision = [this, &AddManifold](RigidBody* A, RigidBody* B) -> bool
    {
        auto* boxA = static_cast<BoxShape*>(A->m_collider.get());
        auto* boxB = static_cast<BoxShape*>(B->m_collider.get());
        
        XMMATRIX tA = A->GetWorldTransform();
        XMMATRIX tB = B->GetWorldTransform();
        
        XMVECTOR pA = tA.r[3];
        XMVECTOR pB = tB.r[3];
        XMVECTOR d = pB - pA;

        XMVECTOR A_axis[3] = { tA.r[0], tA.r[1], tA.r[2] };
        XMVECTOR B_axis[3] = { tB.r[0], tB.r[1], tB.r[2] };

        float minPenetration = FLT_MAX;
        int bestAxisIndex = -1; 
        XMVECTOR bestAxis = XMVectorZero();

        // --------------------------------------------------------------------------------
        // HELPER: SAT Axis Test
        // --------------------------------------------------------------------------------
        auto TestAxis = [&](XMVECTOR axis, int index) -> bool
        {
            // CORE_TRACE(axis);
            float l = XMVectorGetX(XMVector3Length(axis));
            if (l < 1.0e-4f) return true;

            float invL = 1.0f / l;
            axis = XMVectorScale(axis, invL);

            float rA = boxA->HalfExtents.x * fabsf(XMVectorGetX(XMVector3Dot(A_axis[0], axis))) +
                       boxA->HalfExtents.y * fabsf(XMVectorGetX(XMVector3Dot(A_axis[1], axis))) +
                       boxA->HalfExtents.z * fabsf(XMVectorGetX(XMVector3Dot(A_axis[2], axis)));

            float rB = boxB->HalfExtents.x * fabsf(XMVectorGetX(XMVector3Dot(B_axis[0], axis))) +
                       boxB->HalfExtents.y * fabsf(XMVectorGetX(XMVector3Dot(B_axis[1], axis))) +
                       boxB->HalfExtents.z * fabsf(XMVectorGetX(XMVector3Dot(B_axis[2], axis)));

            float dist = fabsf(XMVectorGetX(XMVector3Dot(d, axis)));
            float penetration = (rA + rB) - dist;

            if (penetration < 0.0f) return false;

            // Bias: Face > Edge
            float bias = (index < 6) ? 1.05f : 1.0f;
            
            if (penetration * bias < minPenetration)
            {
                minPenetration = penetration;
                bestAxisIndex = index;
                bestAxis = axis;
                if (XMVectorGetX(XMVector3Dot(d, bestAxis)) < 0.0f) bestAxis = -bestAxis;
            }
            return true;
        };

        // --------------------------------------------------------------------------------
        // PHASE 1: SAT Loop
        // --------------------------------------------------------------------------------
        for (int i = 0; i < 3; i++) if (!TestAxis(A_axis[i], i)) return false;
        for (int i = 0; i < 3; i++) if (!TestAxis(B_axis[i], i + 3)) return false;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                XMVECTOR cross = XMVector3Cross(A_axis[i], B_axis[j]);
                if (!TestAxis(cross, 6 + i * 3 + j)) return false;
            }
        }

        // --------------------------------------------------------------------------------
        // PHASE 2: Manifold & ID Generation
        // --------------------------------------------------------------------------------
        ContactManifold manifold;
        manifold.BodyA = A;
        manifold.BodyB = B;

        // Struct để giữ ID qua quá trình Clipping
        struct ClipVertex {
            XMVECTOR V;
            ContactID Id;
        };

        // --- CASE: FACE-FACE ---
        if (bestAxisIndex < 6)
        {
            RigidBody* RefBody = (bestAxisIndex < 3) ? A : B;
            RigidBody* IncBody = (bestAxisIndex < 3) ? B : A;
            BoxShape* RefBox  = (bestAxisIndex < 3) ? boxA : boxB;
            BoxShape* IncBox  = (bestAxisIndex < 3) ? boxB : boxA;
            XMMATRIX   RefTm   = RefBody->GetWorldTransform();
            XMMATRIX   IncTm   = IncBody->GetWorldTransform();

            XMVECTOR refNormalW = (bestAxisIndex < 3) ? bestAxis : -bestAxis;

            // 1. Identify Reference Face Index (0..5)
            // Logic: Trục local nào của RefBody song song với Normal nhất?
            XMVECTOR localRefN = XMVector3TransformNormal(refNormalW, XMMatrixInverse(nullptr, RefTm));
            int refAxisIdx = 0;
            float maxDot = -FLT_MAX;
            for(int i=0; i<3; ++i) {
                float dot = XMVectorGetByIndex(localRefN, i);
                if(dot > maxDot) { maxDot = dot; refAxisIdx = i; } // Dương
            }
            // Index mặt: 0(+X), 1(-X), 2(+Y), 3(-Y), 4(+Z), 5(-Z)
            uint8_t RefFaceID = 0;
            {
                 float absX = fabsf(XMVectorGetX(localRefN));
                 float absY = fabsf(XMVectorGetY(localRefN));
                 float absZ = fabsf(XMVectorGetZ(localRefN));
                 if(absY > absX && absY > absZ) RefFaceID = 2;
                 else if(absZ > absX) RefFaceID = 4;
                 
                 // Check sign
                 float val = XMVectorGetByIndex(localRefN, RefFaceID/2);
                 if(val < 0) RefFaceID++;
            }

            // 2. Identify Incident Face
            XMVECTOR refNormalInInc = XMVector3TransformNormal(refNormalW, XMMatrixInverse(nullptr, IncTm));
            int incAxisIdx = 0;
            float minDot = FLT_MAX;
            for (int i = 0; i < 3; i++)
            {
                float dot = XMVectorGetByIndex(refNormalInInc, i);
                if (dot < minDot) { minDot = dot; incAxisIdx = i; }
                if (-dot < minDot) { minDot = -dot; incAxisIdx = i; }
            }
            float incSign = (XMVectorGetByIndex(refNormalInInc, incAxisIdx) < 0) ? 1.0f : -1.0f;

            // 3. Build Incident Face Vertices & Assign Initial IDs
            // ID Rule: 
            // - TypeA = 2 (Face), IndexA = RefFaceID
            // - TypeB = 0 (Vertex), IndexB = Global Vertex ID on Box (0..7)
            
            std::vector<ClipVertex> polygon;
            int u = (incAxisIdx + 1) % 3;
            int v = (incAxisIdx + 2) % 3;
            float eInc = (incAxisIdx==0)?IncBox->HalfExtents.x : (incAxisIdx==1)?IncBox->HalfExtents.y : IncBox->HalfExtents.z;
            float eU   = (u==0)?IncBox->HalfExtents.x : (u==1)?IncBox->HalfExtents.y : IncBox->HalfExtents.z;
            float eV   = (v==0)?IncBox->HalfExtents.x : (v==1)?IncBox->HalfExtents.y : IncBox->HalfExtents.z;

            XMVECTOR cPos = IncTm.r[3] + IncTm.r[incAxisIdx] * incSign * eInc;
            XMVECTOR axisU = IncTm.r[u];
            XMVECTOR axisV = IncTm.r[v];
            
            // Các tổ hợp dấu để tạo 4 đỉnh (+u+v, -u+v, -u-v, +u-v)
            float signs[4][2] = { {1,1}, {-1,1}, {-1,-1}, {1,-1} };

            for(int i=0; i<4; ++i)
            {
                ClipVertex cv;
                cv.V = cPos + axisU * signs[i][0] * eU + axisV * signs[i][1] * eV;
                
                // Tính Global Vertex Index (0..7) cho ID
                // Bit 0: sign X, Bit 1: sign Y, Bit 2: sign Z
                XMVECTOR localV = XMVector3Transform(cv.V, XMMatrixInverse(nullptr, IncTm));
                uint8_t vIdx = 0;
                if(XMVectorGetX(localV) < 0) vIdx |= 1;
                if(XMVectorGetY(localV) < 0) vIdx |= 2;
                if(XMVectorGetZ(localV) < 0) vIdx |= 4;

                cv.Id.Features.TypeA = 2; // Face
                cv.Id.Features.IndexA = RefFaceID;
                cv.Id.Features.TypeB = 0; // Vertex
                cv.Id.Features.IndexB = vIdx;

                if (RefBody == B) { // Swap nếu Ref là B để consistency
                    std::swap(cv.Id.Features.TypeA, cv.Id.Features.TypeB);
                    std::swap(cv.Id.Features.IndexA, cv.Id.Features.IndexB);
                }

                polygon.push_back(cv);
            }

            // 4. Clip against Ref Face Side Planes
            // Ref Face Axis: refAxisIdx (0,1,2). Side axes are the other two.
            int rU = (refAxisIdx + 1) % 3;
            int rV = (refAxisIdx + 2) % 3;
            float eRU = (rU==0)?RefBox->HalfExtents.x : (rU==1)?RefBox->HalfExtents.y : RefBox->HalfExtents.z;
            float eRV = (rV==0)?RefBox->HalfExtents.x : (rV==1)?RefBox->HalfExtents.y : RefBox->HalfExtents.z;
            XMVECTOR refCenter = RefTm.r[3];
            XMVECTOR rAxisU = RefTm.r[rU];
            XMVECTOR rAxisV = RefTm.r[rV];

            auto ClipSide = [&](XMVECTOR n, float dist, uint8_t clipEdgeID)
            {
                if (polygon.empty()) return;
                std::vector<ClipVertex> nextPoly;
                ClipVertex v1 = polygon.back();
                float d1 = XMVectorGetX(XMVector3Dot(n, v1.V)) - dist;

                for (const auto& v2 : polygon)
                {
                    float d2 = XMVectorGetX(XMVector3Dot(n, v2.V)) - dist;

                    if (d1 <= 0.0f && d2 <= 0.0f) { // Keep Inside
                        nextPoly.push_back(v2);
                    }
                    else if (d1 <= 0.0f && d2 > 0.0f) { // Exit
                        float t = d1 / (d1 - d2);
                        ClipVertex cv;
                        cv.V = v1.V + (v2.V - v1.V) * t;
                        cv.Id = v1.Id; 
                        nextPoly.push_back(cv);
                    }
                    else if (d1 > 0.0f && d2 <= 0.0f) { // Enter
                        float t = d1 / (d1 - d2);
                        ClipVertex cv;
                        cv.V = v1.V + (v2.V - v1.V) * t;
                        cv.Id = v2.Id; // Inherit ID from v2
                        nextPoly.push_back(cv);
                        nextPoly.push_back(v2);
                    }
                    v1 = v2; d1 = d2;
                }
                polygon = nextPoly;
            };

            // Clip 4 cạnh
            ClipSide( rAxisU, XMVectorGetX(XMVector3Dot(rAxisU, refCenter)) + eRU, 0);
            ClipSide(-rAxisU, XMVectorGetX(XMVector3Dot(-rAxisU, refCenter)) + eRU, 1);
            ClipSide( rAxisV, XMVectorGetX(XMVector3Dot(rAxisV, refCenter)) + eRV, 2);
            ClipSide(-rAxisV, XMVectorGetX(XMVector3Dot(-rAxisV, refCenter)) + eRV, 3);

            // 5. Keep Points below Ref Face
            float refOffset = (refAxisIdx==0)?RefBox->HalfExtents.x : (refAxisIdx==1)?RefBox->HalfExtents.y : RefBox->HalfExtents.z;
            XMVECTOR refPlanePos = refCenter + refNormalW * refOffset;
            float planeDist = XMVectorGetX(XMVector3Dot(refNormalW, refPlanePos));

            for (const auto& cv : polygon)
            {
                float dist = XMVectorGetX(XMVector3Dot(refNormalW, cv.V)) - planeDist;
                if (dist <= 1e-3f) 
                {
                    Contact cp;
                    cp.Position = cv.V;
                    cp.Normal = bestAxis;
                    cp.Penetration = -dist;
                    cp.Id = cv.Id;
                    manifold.Contacts.push_back(cp);
                }
            }
        }
        // --- CASE: EDGE-EDGE ---
        else
        {
            int edgeAxisA = (bestAxisIndex - 6) / 3;
            int edgeAxisB = (bestAxisIndex - 6) % 3;

            // Helper xác định Edge Index (0..11) từ trục và normal
            auto GetEdgeID = [](XMVECTOR normal, XMMATRIX tm, int axis) -> uint8_t {
                int u = (axis+1)%3; int v = (axis+2)%3;
                float dotU = XMVectorGetX(XMVector3Dot(normal, tm.r[u]));
                float dotV = XMVectorGetX(XMVector3Dot(normal, tm.r[v]));
                // Index = Axis * 4 + Quadrant(0..3)
                int q = 0;
                if (dotU < 0) q |= 2;
                if (dotV < 0) q |= 1;
                return (uint8_t)(axis * 4 + q);
            };

            uint8_t idA = GetEdgeID( bestAxis, tA, edgeAxisA);
            uint8_t idB = GetEdgeID(-bestAxis, tB, edgeAxisB);

            // (Giữ nguyên đoạn tính toán hình học Edge-Edge cũ)
            auto GetSupportEdge = [](BoxShape* box, XMMATRIX tm, int axisIdx, XMVECTOR normal, XMVECTOR& outP1, XMVECTOR& outP2)
            {
                XMVECTOR center = tm.r[3];
                int u = (axisIdx + 1) % 3;
                int v = (axisIdx + 2) % 3;
                float eU = (u == 0) ? box->HalfExtents.x : ((u == 1) ? box->HalfExtents.y : box->HalfExtents.z);
                float eV = (v == 0) ? box->HalfExtents.x : ((v == 1) ? box->HalfExtents.y : box->HalfExtents.z);
                float eAxis = (axisIdx == 0) ? box->HalfExtents.x : ((axisIdx == 1) ? box->HalfExtents.y : box->HalfExtents.z);
                float dotU = XMVectorGetX(XMVector3Dot(normal, tm.r[u]));
                float dotV = XMVectorGetX(XMVector3Dot(normal, tm.r[v]));
                float signU = (dotU > 0) ? 1.0f : -1.0f;
                float signV = (dotV > 0) ? 1.0f : -1.0f;
                XMVECTOR pCenter = center + tm.r[u] * signU * eU + tm.r[v] * signV * eV;
                outP1 = pCenter + tm.r[axisIdx] * eAxis;
                outP2 = pCenter - tm.r[axisIdx] * eAxis;
            };

            XMVECTOR p1A, p2A, p1B, p2B;
            GetSupportEdge(boxA, tA, edgeAxisA, bestAxis, p1A, p2A);
            GetSupportEdge(boxB, tB, edgeAxisB, -bestAxis, p1B, p2B);

            XMVECTOR d1 = p2A - p1A;
            XMVECTOR d2 = p2B - p1B;
            XMVECTOR r = p1A - p1B;
            float a = XMVectorGetX(XMVector3Dot(d1, d1));
            float e = XMVectorGetX(XMVector3Dot(d2, d2));
            float f = XMVectorGetX(XMVector3Dot(d2, r));
            float c = XMVectorGetX(XMVector3Dot(d1, r));
            float b = XMVectorGetX(XMVector3Dot(d1, d2));
            float denom = a * e - b * b;
            float s = 0.0f, t = 0.0f;
            if (denom != 0.0f) s = std::clamp((b * f - c * e) / denom, 0.0f, 1.0f);
            t = (b * s + f) / e;
            if (t < 0.0f) { t = 0.0f; s = std::clamp(-c/a, 0.0f, 1.0f); }
            else if (t > 1.0f) { t = 1.0f; s = std::clamp((b-c)/a, 0.0f, 1.0f); }
            XMVECTOR cA = p1A + d1 * s;
            XMVECTOR cB = p1B + d2 * t;

            Contact cp;
            cp.Position = (cA + cB) * 0.5f;
            cp.Normal = bestAxis;
            cp.Penetration = minPenetration;
            
            // SET ID CHUẨN EDGE-EDGE
            cp.Id.Features.TypeA = 1; // Edge
            cp.Id.Features.IndexA = idA;
            cp.Id.Features.TypeB = 1; // Edge
            cp.Id.Features.IndexB = idB;

            manifold.Contacts.push_back(cp);
        }

        if (!manifold.Contacts.empty())
        {
            AddManifold(manifold);
            return true;
        }
        return false;
    };
    
    for (auto [A, B] : potentialPairs)
    {
        if (A->m_collider == nullptr || B->m_collider == nullptr) continue;

        auto shapeA = A->m_collider->Type;
        auto shapeB = B->m_collider->Type;
        if (shapeA == ShapeType::Box && shapeB == ShapeType::Box)
        {
            if (BoxBoxCollision(A, B) == false)
            {
                m_contactManifolds.erase({A, B, {}});
            }
        }
    }
}


void PhysicsSystem::SolveConstraints(float invDt)
{
    struct SolverConstraint
    {
        RigidBody* BodyA;
        RigidBody* BodyB;
        
        // Dữ liệu hình học & Vật lý
        XMVECTOR Normal;
        XMVECTOR Tangent1;
        XMVECTOR Tangent2;
        XMVECTOR Position;

        float Penetration;
        float NormalSplitImpulseAccum;

        float NormalMass;       // Effective Mass của Normal
        float Tangent1Mass;     // Effective Mass của Tangent1
        float Tangent2Mass;     // Effective Mass của Tangent2
        float RestitutionBias;  // Bias phục hổi

        float Friction;

        // Con trỏ trỏ ngược lại Manifold gốc để Write-back (lưu tích lũy)
        float* NormalImpulseAccumPtr;
        float* Tangent1ImpulseAccumPtr;
        float* Tangent2ImpulseAccumPtr;
    };

    // Config Solver
    const int velocityIterations = 16;
    const float velocityThreshold = 0.5f;
    const float k_betaSplitImpulse = 0.2f;
    const float k_slop = 0.01f;                 // Dộ lún cho phép

    std::vector<SolverConstraint> constraints;
    constraints.reserve(m_contactManifolds.size() * 4);

    // =================================================================================
    // 1. PRE-SOLVE: Prepare Data & Warm Starting
    // =================================================================================
    for (auto& manifold : m_contactManifolds)
    {
        // Hack: const_cast để ghi xung lực tích lũy vào Set
        auto& mutableManifold = const_cast<ContactManifold&>(manifold);
        
        RigidBody* bA = mutableManifold.BodyA;
        RigidBody* bB = mutableManifold.BodyB;
        float invMassA = bA->GetInvMass();
        float invMassB = bB->GetInvMass();
        XMMATRIX invIA = bA->GetInvInertiaWorld();
        XMMATRIX invIB = bB->GetInvInertiaWorld();

        float friction = std::sqrtf(bA->GetFriction() * bB->GetFriction());
        float restitution = std::min(bA->GetRestitution(), bB->GetRestitution());
        for (auto& contact : mutableManifold.Contacts)
        {
            SolverConstraint sc;
            sc.BodyA = bA;
            sc.BodyB = bB;
            sc.Normal = contact.Normal;
            sc.Tangent1 = XMVectorZero();
            sc.Tangent2 = XMVectorZero();
            sc.Position = contact.Position;
            sc.Penetration = contact.Penetration;
            sc.NormalSplitImpulseAccum = 0.0f;
            sc.Friction = friction;
            sc.NormalImpulseAccumPtr = &contact.NormalImpulseAccum;
            sc.Tangent1ImpulseAccumPtr = &contact.Tangent1ImpulseAccum;
            sc.Tangent2ImpulseAccumPtr = &contact.Tangent2ImpulseAccum;

            // Chọn bừa
            XMVECTOR arbitrary = (std::abs(XMVectorGetX(sc.Normal)) >= 0.57735f) 
                                ? XMVectorSet(0, 1, 0, 0)
                                : XMVectorSet(1, 0, 0, 0);
            sc.Tangent1 = XMVector3Cross(sc.Normal, arbitrary);
            sc.Tangent2 = XMVector3Cross(sc.Normal, sc.Tangent1);

            // 1.1 Tính rA, rB
            XMVECTOR rA = XMVectorSubtract(contact.Position, bA->GetPosition());
            XMVECTOR rB = XMVectorSubtract(contact.Position, bB->GetPosition());

            // 1.2 Tính Effective Mass
            // K = 1/mA + 1/mB + (rA x n)^T * IA^-1 * (rA x n) + ...
            {
                XMVECTOR rnA = XMVector3Cross(rA, sc.Normal);
                XMVECTOR rnB = XMVector3Cross(rB, sc.Normal);
                
                float kNormal = invMassA + invMassB;
                kNormal += XMVectorGetX(XMVector3Dot(rnA, XMVector3TransformNormal(rnA, invIA)));
                kNormal += XMVectorGetX(XMVector3Dot(rnB, XMVector3TransformNormal(rnB, invIB)));
                
                sc.NormalMass = (kNormal > 1e-5f) ? (1.0f / kNormal) : 0.0f;
            }
            {
                XMVECTOR rt1A = XMVector3Cross(rA, sc.Tangent1);
                XMVECTOR rt1B = XMVector3Cross(rB, sc.Tangent1);
                
                float kTangent1 = invMassA + invMassB;
                kTangent1 += XMVectorGetX(XMVector3Dot(rt1A, XMVector3TransformNormal(rt1A, invIA)));
                kTangent1 += XMVectorGetX(XMVector3Dot(rt1B, XMVector3TransformNormal(rt1B, invIB)));
                
                sc.Tangent1Mass = (kTangent1 > 1e-5f) ? (1.0f / kTangent1) : 0.0f;
            }
            {
                XMVECTOR rt2A = XMVector3Cross(rA, sc.Tangent2);
                XMVECTOR rt2B = XMVector3Cross(rB, sc.Tangent2);
                
                float kTangent2 = invMassA + invMassB;
                kTangent2 += XMVectorGetX(XMVector3Dot(rt2A, XMVector3TransformNormal(rt2A, invIA)));
                kTangent2 += XMVectorGetX(XMVector3Dot(rt2B, XMVector3TransformNormal(rt2B, invIB)));
                
                sc.Tangent2Mass = (kTangent2 > 1e-5f) ? (1.0f / kTangent2) : 0.0f;
            }

            // 1.3 Tính Bias (Restitution)
            sc.RestitutionBias = 0.0f;
            XMVECTOR vA = bA->GetPointVelocity(sc.Position);
            XMVECTOR vB = bB->GetPointVelocity(sc.Position);
            XMVECTOR vRel = XMVectorSubtract(vB, vA);
            float vn = XMVectorGetX(XMVector3Dot(vRel, sc.Normal));
            if (vn <= -velocityThreshold)
            {
                sc.RestitutionBias = restitution * vn;
            }

            // 1.4 Warm Starting
            float Pn = *sc.NormalImpulseAccumPtr;
            float Pt1 = *sc.Tangent1ImpulseAccumPtr;
            float Pt2 = *sc.Tangent2ImpulseAccumPtr;

            // Tổng hợp Impulse từ frame trước: P = Pn * n + Pt * t
            XMVECTOR P = (sc.Normal * Pn + sc.Tangent1 * Pt1 + sc.Tangent2 * Pt2);
            bA->ApplyImpulse(-P, sc.Position);
            bB->ApplyImpulse(P, sc.Position);

            constraints.push_back(sc);

#ifdef DEBUG
            ContactDebugData contactDebugData;
            DirectX::XMStoreFloat3(&contactDebugData.Position, sc.Position);
            DirectX::XMStoreFloat3(&contactDebugData.AVelocityAtPosition, vA);
            DirectX::XMStoreFloat3(&contactDebugData.BVelocityAtPosition, vB);
            m_contactDebugData.push_back(contactDebugData);
#endif
        }
    }

    // =================================================================================
    // 2. SOLVE ITERATIONS
    // =================================================================================
    // CORE_TRACE("Begin0 {}", constraints.size());
    for (int i = 0; i < velocityIterations; ++i)
    {
        for (auto& c : constraints)
        {
            // if (i == velocityIterations - 1) {
            //     CORE_TRACE("Begin1:  {}", c.Position);
            //     CORE_TRACE("Begin2:  {} {} {}", *c.NormalImpulseAccumPtr, *c.Tangent1ImpulseAccumPtr, *c.Tangent2ImpulseAccumPtr);
            //     CORE_TRACE("Begin3:  {}\n", c.NormalSplitImpulseAccum);
            // }
            XMVECTOR vA = XMVectorZero();
            XMVECTOR vB = XMVectorZero();
            XMVECTOR vRel = XMVectorZero();
            float vn = 0.0f;

            // -------------------------------------------------------------------------
            // A. SOLVE NORMAL
            // -------------------------------------------------------------------------
            vA = c.BodyA->GetPointVelocity(c.Position);
            vB = c.BodyB->GetPointVelocity(c.Position);
            vRel = XMVectorSubtract(vB, vA);
            vn = XMVectorGetX(XMVector3Dot(vRel, c.Normal));

            // Formula: lambda = M * -(vn + bias)
            float lambda = c.NormalMass * -(vn + c.RestitutionBias);
            float oldImpulse = *c.NormalImpulseAccumPtr;
            float newImpulse = std::max(0.0f, oldImpulse + lambda);
            lambda = newImpulse - oldImpulse;
            *c.NormalImpulseAccumPtr = newImpulse;

            // Apply Normal Impulse
            XMVECTOR Pn = XMVectorScale(c.Normal, lambda);
            c.BodyA->ApplyImpulse(-Pn, c.Position);
            c.BodyB->ApplyImpulse(Pn, c.Position);

            
            // Position correction (đáng ra phải tách vòng lặp riêng, lười vãi)
            vA = c.BodyA->GetPointSplitVelocity(c.Position);
            vB = c.BodyB->GetPointSplitVelocity(c.Position);
            vRel = XMVectorSubtract(vB, vA);
            vn = XMVectorGetX(XMVector3Dot(vRel, c.Normal));
            
            float biasPen = -k_betaSplitImpulse * invDt * std::max(0.0f, c.Penetration - k_slop);
            float lambdaSplit = c.NormalMass * -(vn + biasPen);
            float oldSplitImpulse = c.NormalSplitImpulseAccum;
            float newSplitImpulse = std::max(0.0f, oldSplitImpulse + lambdaSplit);
            lambdaSplit = newSplitImpulse - oldSplitImpulse;
            c.NormalSplitImpulseAccum = newSplitImpulse;
            
            XMVECTOR PSplit = XMVectorScale(c.Normal, lambdaSplit);
            c.BodyA->ApplySplitImpulse(-PSplit, c.Position);
            c.BodyB->ApplySplitImpulse(PSplit, c.Position);
            

            // -------------------------------------------------------------------------
            // B. SOLVE TANGENT (Friction)
            // -------------------------------------------------------------------------
            float maxPt = c.Friction * *c.NormalImpulseAccumPtr;
            
            // Tangent1
            vA = c.BodyA->GetPointVelocity(c.Position);
            vB = c.BodyB->GetPointVelocity(c.Position);
            vRel = XMVectorSubtract(vB, vA);
            float vt1 = XMVectorGetX(XMVector3Dot(vRel, c.Tangent1));

            float lambdaT1 = c.Tangent1Mass * -vt1;
            float oldT1Impulse = *c.Tangent1ImpulseAccumPtr;
            float newT1Impulse = std::clamp(oldT1Impulse + lambdaT1, -maxPt, maxPt);
            lambdaT1 = newT1Impulse - oldT1Impulse;
            *c.Tangent1ImpulseAccumPtr = newT1Impulse;

            XMVECTOR Pt1 = XMVectorScale(c.Tangent1, lambdaT1);
            c.BodyA->ApplyImpulse(-Pt1, c.Position);
            c.BodyB->ApplyImpulse(Pt1, c.Position);

            // Tangent2
            vA = c.BodyA->GetPointVelocity(c.Position);
            vB = c.BodyB->GetPointVelocity(c.Position);
            vRel = XMVectorSubtract(vB, vA);
            float vt2 = XMVectorGetX(XMVector3Dot(vRel, c.Tangent2));

            float lambdaT2 = c.Tangent2Mass * -vt2;
            float oldT2Impulse = *c.Tangent2ImpulseAccumPtr;
            float newT2Impulse = std::clamp(oldT2Impulse + lambdaT2, -maxPt, maxPt);
            lambdaT2 = newT2Impulse - oldT2Impulse;
            *c.Tangent2ImpulseAccumPtr = newT2Impulse;

            XMVECTOR Pt2 = XMVectorScale(c.Tangent2, lambdaT2);
            c.BodyA->ApplyImpulse(-Pt2, c.Position);
            c.BodyB->ApplyImpulse(Pt2, c.Position);
        }
    }
}


} // namespace Core::Physics
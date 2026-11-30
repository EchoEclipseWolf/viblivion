// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/hkshapetype.h).

#include <hkbase/hkBase.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkmath/hkMath.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090B980 XB1.2.1 0x8282D430 PC1.2 0x00763B60 PC1.1 0x007FD920 PC1.0 0x007FD7A0 XB1.0 ?.
void HK_CALL hkRegisterAlternateShapeTypes(hkCollisionDispatcher* dis)
{
    //
    //  Warning: order is important, later entries override earlier entries
    //
    dis->registerAlternateShapeType(HK_SHAPE_SPHERE, HK_SHAPE_CONVEX);
    dis->registerAlternateShapeType(HK_SHAPE_TRIANGLE, HK_SHAPE_CONVEX);
    dis->registerAlternateShapeType(HK_SHAPE_BOX, HK_SHAPE_CONVEX);
    dis->registerAlternateShapeType(HK_SHAPE_CAPSULE, HK_SHAPE_CONVEX);
    dis->registerAlternateShapeType(HK_SHAPE_CYLINDER, HK_SHAPE_CONVEX);
    dis->registerAlternateShapeType(HK_SHAPE_CONVEX_VERTICES, HK_SHAPE_CONVEX);
    dis->registerAlternateShapeType(HK_SHAPE_CONVEX_TRANSLATE, HK_SHAPE_CONVEX);
    dis->registerAlternateShapeType(HK_SHAPE_CONVEX_TRANSFORM, HK_SHAPE_CONVEX);
    dis->registerAlternateShapeType(HK_SHAPE_CONVEX_PIECE, HK_SHAPE_CONVEX);

    dis->registerAlternateShapeType(HK_SHAPE_TRIANGLE_COLLECTION, HK_SHAPE_COLLECTION);
    dis->registerAlternateShapeType(HK_SHAPE_LIST, HK_SHAPE_COLLECTION);

    dis->registerAlternateShapeType(HK_SHAPE_CONVEX_LIST, HK_SHAPE_LIST);

    dis->registerAlternateShapeType(HK_SHAPE_MOPP, HK_SHAPE_BV_TREE);

    dis->registerAlternateShapeType(HK_SHAPE_CONVEX, HK_SHAPE_SPHERE_REP);

    dis->registerAlternateShapeType(HK_SHAPE_PLANE, HK_SHAPE_HEIGHT_FIELD);
    dis->registerAlternateShapeType(HK_SHAPE_SAMPLED_HEIGHT_FIELD, HK_SHAPE_HEIGHT_FIELD);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090BA40 XB1.2.1 ? PC1.2 0x00763C20 PC1.1 0x007FD9E0 PC1.0 0x007FD860 XB1.0 ?.
const char* HK_CALL hkGetShapeTypeName(hkShapeType type)
{
#define X(a) case a: return #a; break
    switch (type)
    {
        X(HK_SHAPE_ALL);
        X(HK_SHAPE_CONVEX);
        X(HK_SHAPE_COLLECTION);
        X(HK_SHAPE_BV_TREE);
        X(HK_SHAPE_SPHERE);
        X(HK_SHAPE_TRIANGLE);
        X(HK_SHAPE_BOX);
        X(HK_SHAPE_CAPSULE);
        X(HK_SHAPE_CYLINDER);
        X(HK_SHAPE_CONVEX_VERTICES);
        X(HK_SHAPE_CONVEX_PIECE);
        X(HK_SHAPE_MULTI_SPHERE);
        X(HK_SHAPE_LIST);
        X(HK_SHAPE_CONVEX_LIST);
        X(HK_SHAPE_TRIANGLE_COLLECTION);
        X(HK_SHAPE_MULTI_RAY);
        X(HK_SHAPE_HEIGHT_FIELD);
        X(HK_SHAPE_SAMPLED_HEIGHT_FIELD);
        X(HK_SHAPE_SPHERE_REP);
        X(HK_SHAPE_TRI_PATCH);
        X(HK_SHAPE_BV);
        X(HK_SHAPE_PLANE);
        X(HK_SHAPE_MOPP);
        X(HK_SHAPE_TRANSFORM);
        X(HK_SHAPE_CONVEX_TRANSLATE);
        X(HK_SHAPE_CONVEX_TRANSFORM);
        X(HK_SHAPE_PHANTOM_CALLBACK);
        X(HK_SHAPE_USER0);
        X(HK_SHAPE_USER1);
        X(HK_SHAPE_USER2);
        default: return "unknown";
    }
#undef X
}

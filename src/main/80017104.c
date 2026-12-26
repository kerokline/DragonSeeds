#include "common.h"
#include "exe.h"

/* One source file of the game: the pose of a model. The functions are in the
 * order of the source file, which is the order on JP. On US, -O3 puts the small
 * function at the end (docs/exe-files.md). Do not change the order. */

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} S16V3;

typedef struct {
    S16V3 r;
    S16V3 t;
} RootPose;

typedef struct {
    u8 pad[0x38];
    s32 unk38;
    s32 unk3C;
} S800EE5B8;

void GsGetLs(GsCOORDINATE2 *c, MATRIX *m);
void GsGetLw(GsCOORDINATE2 *c, MATRIX *m);
void GsSetLightMatrix(MATRIX *m);
void GsSetLsMatrix(MATRIX *m);
void GsSortObject4(GsDOBJ2 *obj, GsOT *ot, s32 shift, u32 *scratch);
void RotMatrixZYX(SVECTOR *r, MATRIX *m);
void RotTrans(SVECTOR *v0, VECTOR *v1, s32 *flag);
void ScaleMatrix(MATRIX *m, VECTOR *v);
void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);
void TransMatrix(MATRIX *m, VECTOR *v);

/* An object of JOB/VS.X. On JP the exe gets its address from
 * config/overlay_funcs.symbol_addrs.jp.txt. */
extern S800EE5B8 gFighterStats[2] IN_IMAGE(vs);

/* US 0x80017E1C */
void Model_SetObjPos(GsDOBJ2 *obj, s32 x, s32 y, s32 z) {
    MATRIX m;
    MATRIX lm;
    SVECTOR r;

    r.vx = 0;
    r.vy = 0;
    r.vz = 0;
    RotMatrixZYX(&r, &m);
    gModelScale.vx = 0x1000;
    gModelScale.vy = 0x1000;
    gModelScale.vz = 0x1000;
    ScaleMatrix(&m, &gModelScale);
    obj->coord2->coord = m;
    obj->coord2->flg = 0;
    obj->coord2->coord.t[0] = x;
    obj->coord2->coord.t[1] = y;
    obj->coord2->coord.t[2] = z;
    GsGetLw(obj->coord2, &lm);
    GsSetLightMatrix(&lm);
    GsGetLs(obj->coord2, &lm);
    GsSetLsMatrix(&lm);
}

/* The place at an offset in the model file.
 * REFACTOR(order): + 4 - 4 changes no value. The compiler then adds the
 * offset first and the pointer second. */
static inline u8 *Model_At(s32 *hdr, s32 offset) {
    return (u8 *)hdr + (offset + 4) - 4;
}

/* US 0x80017104 */
void Model_PoseAndDraw(s32 arg0, s16 arg1, s32 *hdr, s32 arg3, s32 arg4) {
    MATRIX m10;
    MATRIX m30;
    SVECTOR v50;
    SVECTOR rot;
    VECTOR tr;
    VECTOR v70;
    s32 flag;
    s16 i;
    s16 j;
    s32 k;
    s16 a;
    s16 b;
    s16 c;
    s32 s;
    GsDOBJ2 *obj;

    gPoseFile = hdr;
    gPoseExtraCount = hdr[0x25] + 1;
    gModelPointCount[arg4] = hdr[gPoseExtraCount * 2 + 0x4C];
    gPosePointOffset = hdr[gPoseExtraCount * 2 + 0x26];
    gPoseJoints = (s16 *)((u8 *)hdr + gPosePointOffset);
    gPoseJointCount = hdr[gPoseExtraCount * 2 + 0x27];
    gPosePartCount = *gPoseJoints++;
    gPoseFrameCount = hdr[arg0 * 2 + 1];
    gPoseMotionOffset = hdr[arg0 * 2];
    gModelFirstPoint[arg4] = gPosePartCount + gPoseExtraCount + 1;
    gPoseRotOffset = hdr[0x24];
    gPoseOffsetTable = (s32 *)Model_At(hdr, gPoseRotOffset) + arg0;
    gPoseRotOffset = *gPoseOffsetTable;
    gPoseFrames = Model_At(hdr, gPoseRotOffset);
    rot.vx = ((RootPose *)gPoseFrames)[arg1].r.x;
    rot.vy = ((RootPose *)gPoseFrames)[arg1].r.y;
    rot.vz = ((RootPose *)gPoseFrames)[arg1].r.z;
    tr.vx = ((RootPose *)gPoseFrames)[arg1].t.x;
    tr.vy = ((RootPose *)gPoseFrames)[arg1].t.y;
    tr.vz = ((RootPose *)gPoseFrames)[arg1].t.z;
    gModelPartX[arg4][gPosePartCount] = tr.vx;
    gModelPartY[arg4][gPosePartCount] = tr.vy;
    gModelPartZ[arg4][gPosePartCount] = tr.vz;
    D_8008BB50 = ((RootPose *)gPoseFrames)->t.z - tr.vz;
    RotMatrixZYX(&rot, &gPoseMatrices[gPosePartCount]);
    TransMatrix(&gPoseMatrices[gPosePartCount], &tr);

    for (j = 0; j < gPoseExtraCount; j++) {
        gPoseRotOffset = gPoseFile[j * 2 + 0x26];
        gPoseOffsetTable = (s32 *)Model_At(hdr, gPoseRotOffset) + arg0;
        gPoseRotOffset = *gPoseOffsetTable;
        gPoseFrames = Model_At(hdr, gPoseRotOffset);
        rot.vx = ((S16V3 *)gPoseFrames)[arg1].x;
        rot.vy = ((S16V3 *)gPoseFrames)[arg1].y;
        rot.vz = ((S16V3 *)gPoseFrames)[arg1].z;
        RotMatrixZYX(&rot, &(gPoseMatrices + 1)[j + gPosePartCount]);
    }

    gPoseJointPos = 0;
    for (i = 0; i < gPoseJointCount; i++) {
        v50.vx = gPoseJoints[gPoseJointPos];
        v50.vy = gPoseJoints[gPoseJointPos + 1];
        v50.vz = gPoseJoints[gPoseJointPos + 2];
        a = gPoseJoints[gPoseJointPos + 3];
        b = gPoseJoints[gPoseJointPos + 4];
        c = gPoseJoints[gPoseJointPos + 5];
        gPoseJointPos += 6;
        if (gPosePartCount < a && a < gPosePartCount + gPoseExtraCount + 1) {
            tr.vx = gModelPartX[arg4][c];
            tr.vy = gModelPartY[arg4][c];
            tr.vz = gModelPartZ[arg4][c];
            TransMatrix(&gPoseMatrices[a], &tr);
        } else if (a != gPosePartCount) {
            gPosePartData = Model_At(hdr, gPoseMotionOffset) + a * gPoseFrameCount * 6;
            rot.vx = ((S16V3 *)gPosePartData)[arg1].x;
            rot.vy = ((S16V3 *)gPosePartData)[arg1].y;
            rot.vz = ((S16V3 *)gPosePartData)[arg1].z;
            RotMatrixZYX(&rot, &gPoseMatrices[a]);
            tr.vx = gModelPartX[arg4][c];
            tr.vy = gModelPartY[arg4][c];
            tr.vz = gModelPartZ[arg4][c];
            TransMatrix(&gPoseMatrices[a], &tr);
        }
        SetRotMatrix(&gPoseMatrices[a]);
        SetTransMatrix(&gPoseMatrices[a]);
        RotTrans(&v50, &v70, &flag);
        gModelPartX[arg4][b] = v70.vx;
        gModelPartY[arg4][b] = v70.vy;
        gModelPartZ[arg4][b] = v70.vz;
        if (arg0 == 8) {
            if (gFighterStats[arg4].unk3C == 9 && (gFighterStats[arg4].unk38 == 9 || gFighterStats[arg4].unk38 == 0x13)) {
                if (b == 0) {
                    a = 0;
                } else if (b == 2) {
                    a = 0x324;
                } else if (b == 0xF) {
                    a = 0x648;
                } else if (b == 0x12) {
                    a = 0x96C;
                } else {
                    continue;
                }
                gPosePartData = (u8 *)hdr + (a + 0x251E2);
                gModelPartX[arg4][b] = ((S16V3 *)gPosePartData)[arg1].x;
                gModelPartY[arg4][b] = ((S16V3 *)gPosePartData)[arg1].y;
                gModelPartZ[arg4][b] = ((S16V3 *)gPosePartData)[arg1].z;
            }
        }
    }

    gPosePointOffset = (&gPoseFile[gPoseExtraCount * 2])[arg0 + 0x34];
    gPoseShotPos = (s16 *)((u8 *)hdr + gPosePointOffset + arg1 * 6);
    gModelShotPos[arg4].vx = gPoseShotPos[0];
    gModelShotPos[arg4].vy = gPoseShotPos[1];
    gModelShotPos[arg4].vz = gPoseShotPos[2];
    gPosePointOffset = (&gPoseFile[gPoseExtraCount * 2])[arg0 + 0x40];
    gPoseHitPos = (s16 *)((u8 *)hdr + gPosePointOffset + arg1 * 6);
    gModelHitPos[arg4].vx = gPoseHitPos[0];
    gModelHitPos[arg4].vy = gPoseHitPos[1];
    gModelHitPos[arg4].vz = gPoseHitPos[2];
    for (i = 0; i < gModelPointCount[arg4]; i++) {
        k = i * 48;
        gPosePointOffset = ((s32 *)((u8 *)&gPoseFile[gPoseExtraCount * 2] + k))[arg0 + 0x4D];
        gPosePointDirs = (s16 *)((u8 *)hdr + gPosePointOffset + arg1 * 6);
        gModelPointDirs[arg4][i].vx = *gPosePointDirs++;
        gModelPointDirs[arg4][i].vy = -*gPosePointDirs++;
        gModelPointDirs[arg4][i].vz = *gPosePointDirs;
    }

    gModelWeaponPos[arg4].vx = gModelPartX[arg4][0];
    gModelWeaponPos[arg4].vy = gModelPartY[arg4][0];
    gModelWeaponPos[arg4].vz = gModelPartZ[arg4][0];
    gModelReflectorPos[arg4].vx = -gModelPartX[arg4][2];
    gModelReflectorPos[arg4].vy = gModelPartY[arg4][2];
    gModelReflectorPos[arg4].vz = gModelPartZ[arg4][2];

    for (i = 0, obj = gModelObjs[arg4]; i <= gPosePartCount; obj++, i++) {
        if (i == gPosePartCount) {
            rot.vx = 0;
            rot.vy = 0;
            rot.vz = 0;
            RotMatrixZYX(&rot, &m10);
            if (gModelBaseHeightSet[arg4] == 0) {
                gModelBaseHeightSet[arg4] = 1;
                gModelBaseHeight[arg4] = gModelPartY[arg4][gPosePartCount];
            }
            s = ((0x6A4 - gModelPartY[arg4][gPosePartCount]) << 12) / (0x6A4 - gModelBaseHeight[arg4]);
            gModelScale.vy = 0x1000;
            gModelScale.vx = (s16)s;
            gModelScale.vz = (s16)s;
            ScaleMatrix(&m10, &gModelScale);
            obj->coord2->coord = m10;
            obj->coord2->flg = 0;
            gPosePointOffset = (&gPoseFile[gPoseExtraCount * 2])[arg0 + 0x28];
            gPoseGroundPos = (s16 *)(Model_At(hdr, gPosePointOffset) + arg1 * 4);
            gModelGroundPos[arg4].vx = gPoseGroundPos[0];
            gModelGroundPos[arg4].vy = 0;
            gModelGroundPos[arg4].vz = gPoseGroundPos[1];
            obj->coord2->coord.t[0] = gPoseGroundPos[0];
            obj->coord2->coord.t[1] = 0;
            obj->coord2->coord.t[2] = gPoseGroundPos[1];
            GsGetLw(obj->coord2, &m30);
            GsSetLightMatrix(&m30);
            GsGetLs(obj->coord2, &m30);
            GsSetLsMatrix(&m30);
            GsSortObject4(obj, &gOt1[gActiveBuffer], 3, PS1_ADDR(0x1F800000));
        } else {
            gPosePartData = Model_At(hdr, gPoseMotionOffset) + i * gPoseFrameCount * 6;
            rot.vx = ((S16V3 *)gPosePartData)[arg1].x;
            rot.vy = ((S16V3 *)gPosePartData)[arg1].y;
            rot.vz = ((S16V3 *)gPosePartData)[arg1].z;
            RotMatrixZYX(&rot, &m10);
            obj->coord2->coord = m10;
            obj->coord2->flg = 0;
            obj->coord2->coord.t[0] = gModelPartX[arg4][i];
            obj->coord2->coord.t[1] = gModelPartY[arg4][i];
            obj->coord2->coord.t[2] = gModelPartZ[arg4][i];
            GsGetLw(obj->coord2, &m30);
            GsSetLightMatrix(&m30);
            GsGetLs(obj->coord2, &m30);
            GsSetLsMatrix(&m30);
            GsSortObject4(obj, &gOt1[gActiveBuffer], 4, PS1_ADDR(0x1F800000));
        }
    }

    Model_SetObjPos(obj, 0, 0, 0);
}

#include <tamtypes.h>
#include <dmaKit.h>
#include <gsKit.h>
#include "tyra_glue.h"
#include "player.h"
#include "bike.h"
#include "traffic.h"
#include "world.h"
#include <kernel.h>
#include <sifrpc.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

void tyra_glue_draw_ground_strip(float x0, float z0, float x1, float z1, float y);
namespace {
struct RGBA { uint8_t r, g, b, a; };
struct Vec3 { float x, y, z; };
struct ScreenTri { float x0, y0, z0, x1, y1, z1, x2, y2, z2, depth; RGBA color; };
constexpr int kScreenW = 640, kScreenH = 448, kMaxTris = 2048;
struct CameraState { float pos_x=0, pos_y=7.5f, pos_z=-14, yaw=0, fov_y=1.05f, near_z=0.6f, far_z=320; } g_cam;
ScreenTri g_tri_queue[kMaxTris];
int g_tri_count = 0;
bool g_frame_open = false;
enum PaintStyle { PAINT_SKY, PAINT_ALLEY_SKY, PAINT_SAND, PAINT_OCEAN, PAINT_ROAD, PAINT_SIDEWALK, PAINT_ALLEY_WALL, PAINT_BUILDING_A, PAINT_BUILDING_B, PAINT_CAR, PAINT_BIKE, PAINT_LEO_PANTS, PAINT_LEO_SHIRT, PAINT_LANE_LINE };
PaintStyle g_paint_style = PAINT_ROAD;
int g_paint_seed = 0;

RGBA resolve_rgba(PaintStyle s, int seed, float shade) {
RGBA c{180,180,180,255};
if (s==PAINT_SKY) c={68,168,235,255};
else if (s==PAINT_ALLEY_SKY) c={34,38,56,255};
else if (s==PAINT_SAND) c={228,198,122,255};
else if (s==PAINT_OCEAN) c={16,108,186,255};
else if (s==PAINT_ROAD) c={54,58,64,255};
else if (s==PAINT_SIDEWALK) c={166,162,152,255};
else if (s==PAINT_ALLEY_WALL) c={72,66,64,255};
else if (s==PAINT_LANE_LINE) c={245,215,70,255};
else if (s==PAINT_BIKE) c={245,210,35,255};
else if (s==PAINT_LEO_PANTS) c={38,56,92,255};
else if (s==PAINT_LEO_SHIRT) c={235,72,48,255};
else if (s==PAINT_BUILDING_A) c={uint8_t(145+((seed*31)%90)), uint8_t(110+((seed*53)%110)), uint8_t(120+((seed*19)%100)), 255};
else if (s==PAINT_BUILDING_B) c={uint8_t(180+((seed*17)%65)), uint8_t(165+((seed*29)%70)), uint8_t(130+((seed*41)%85)), 255};
else if (s==PAINT_CAR) {
    static const RGBA k[8]={{215,45,45,255},{45,130,225,255},{240,220,65,255},{235,238,242,255},{40,175,95,255},{235,120,35,255},{135,75,195,255},{55,60,70,255}};
    c = k[seed & 7];
}
auto cl = [](float v){ return uint8_t(v<0?0:(v>255?255:v)); };
return {cl(c.r*shade), cl(c.g*shade), cl(c.b*shade), c.a};
}
Vec3 world_to_camera(Vec3 p) {
float dx=p.x-g_cam.pos_x, dy=p.y-g_cam.pos_y, dz=p.z-g_cam.pos_z, c=cosf(-g_cam.yaw), s=sinf(-g_cam.yaw);
return {dx*c-dz*s, dy, dx*s+dz*c};
}
bool project_point(Vec3 cp, float* sx, float* sy, float* sz) {
if (cp.z<=g_cam.near_z || cp.z>=g_cam.far_z) return false;
float f = 1.0f/tanf(g_cam.fov_y*0.5f), aspect = float(kScreenW)/kScreenH;
*sx = ((cp.x*f/aspect)/cp.z*0.5f+0.5f)*kScreenW;
*sy = (0.5f-(cp.y*f)/cp.z*0.5f)*kScreenH;
*sz = cp.z;
return true;
}
void push_tri(Vec3 a, Vec3 b, Vec3 c, float shade) {
if (g_tri_count>=kMaxTris) return;
float x0,y0,z0,x1,y1,z1,x2,y2,z2;
if (!project_point(world_to_camera(a),&x0,&y0,&z0)||!project_point(world_to_camera(b),&x1,&y1,&z1)||!project_point(world_to_camera(c),&x2,&y2,&z2)) return;
g_tri_queue[g_tri_count++] = {x0,y0,z0,x1,y1,z1,x2,y2,z2,(z0+z1+z2)/3.0f,resolve_rgba(g_paint_style,g_paint_seed,shade)};
}
void push_quad(Vec3 a, Vec3 b, Vec3 c, Vec3 d, float shade) { push_tri(a,b,c,shade); push_tri(a,c,d,shade); }


void draw_sun_city() {
const float base_z = floorf(g_player.z / 20.0f) * 20.0f;
for (float z = base_z - 20.0f; z < base_z + 180.0f; z += 20.0f) {
float z_next = z + 20.0f;
g_paint_style = PAINT_ROAD;     tyra_glue_draw_ground_strip(-11.0f, z, 11.0f, z_next, 0.0f);
g_paint_style = PAINT_SIDEWALK; tyra_glue_draw_ground_strip(11.0f, z, 18.0f, z_next, 0.2f);
g_paint_style = PAINT_SAND;     tyra_glue_draw_ground_strip(18.0f, z, 55.0f, z_next, -0.3f);
g_paint_style = PAINT_OCEAN;    tyra_glue_draw_ground_strip(55.0f, z, 160.0f, z_next, -1.2f);
}
for (int i = -1; i < 6; i++) {
float h = 14.0f + ((i * 7) % 18);
g_paint_style = PAINT_BUILDING_A; g_paint_seed = i;
tyra_glue_draw_box(-24.0f, h * 0.5f, g_player.z + 20.0f + i * 32.0f, 6.0f, h, 12.0f, 0.0f);
h = 10.0f + ((i * 11) % 14);
g_paint_style = PAINT_BUILDING_B; g_paint_seed = i;
tyra_glue_draw_box(24.0f, h * 0.5f, g_player.z + 24.0f + i * 36.0f, 6.0f, h, 12.0f, 0.0f);
}
for (int i = 0; i < MAX_TRAFFIC_CARS; i++) {
if (g_traffic[i].active) {
  g_paint_style = PAINT_CAR; g_paint_seed = g_traffic[i].color_id;
  tyra_glue_draw_box(g_traffic[i].x, 1.0f, g_traffic[i].z, 2.2f, 1.6f, 4.8f, 0.0f);
}
}
}
} // namespace

static GSGLOBAL *gsGlobal = nullptr;
void tyra_glue_init() {
  if (!gsGlobal) {
    gsGlobal = gsKit_init_global();
    if (gsGlobal) {
      gsGlobal->PSM = GS_PSM_CT24;
      gsGlobal->PSMZ = GS_PSMZ_16S;
      dmaKit_init(D_CTRL_RELE_ON, D_CTRL_MFD_OFF, D_CTRL_STS_UNSPEC, D_CTRL_STD_OFF, D_CTRL_RCYC_8, 1 << DMA_CHANNEL_GIF);
      dmaKit_chan_init(DMA_CHANNEL_GIF);
      gsKit_init_screen(gsGlobal);
      gsKit_mode_switch(gsGlobal, GS_ONESHOT);
      if (gsGlobal->Test) { gsGlobal->Test->ZTE = GS_SETTING_OFF; gsGlobal->Test->ZTST = 1; }
    }
  } SifInitRpc(0); g_tri_count=0; g_frame_open=false; printf("[TYRA GLUE] OK\n"); }
void tyra_glue_poll_input(InputState* o) { if(!o)return; memset(o,0,sizeof(*o)); o->move_z=1; o->cross=o->triangle=o->pedal=true; }
void tyra_glue_set_camera(float x,float y,float z,float yaw) { g_cam.yaw=yaw; g_cam.pos_x=x-sinf(yaw)*11; g_cam.pos_y=y+5.2f; g_cam.pos_z=z-cosf(yaw)*11; }
void tyra_glue_draw_ground_strip(float x0,float z0,float x1,float z1,float y) { push_quad({x0,y,z0},{x0,y,z1},{x1,y,z1},{x1,y,z0},1.0f); }
void tyra_glue_draw_box(float cx,float cy,float cz,float sx,float sy,float sz,float yaw) {
float hx=sx*0.5f,hy=sy*0.5f,hz=sz*0.5f,c=cosf(yaw),s=sinf(yaw);
auto r=[&](float x,float y,float z)->Vec3{return{cx+x*c+z*s,cy+y,cz-x*s+z*c};};
Vec3 a=r(-hx,-hy,-hz),b=r(hx,-hy,-hz),d=r(hx,-hy,hz),e=r(-hx,-hy,hz),f=r(-hx,hy,-hz),g=r(hx,hy,-hz),h=r(hx,hy,hz),i=r(-hx,hy,hz);
push_quad(i,h,g,f,1.15f); push_quad(e,d,h,i,1.0f); push_quad(b,a,f,g,0.85f); push_quad(a,e,i,f,0.92f); push_quad(d,b,g,h,0.78f);
}
static void draw_bike_and_leo(float py) {
    const float cy = cosf(g_bike.yaw);
    const float sy = sinf(g_bike.yaw);
    auto part = [&](float lx, float ly, float lz, float sx, float sy_sz, float sz, PaintStyle style, float yaw) {
        const float wx = g_bike.x + (lx * cy - lz * sy);
        const float wz = g_bike.z + (lx * sy + lz * cy);
        g_paint_style = style;
        tyra_glue_draw_box(wx, g_bike.y + ly, wz, sx, sy_sz, sz, yaw);
    };
        part(0.0f, 0.34f, -0.68f, 0.14f, 0.68f, 0.68f, PAINT_BIKE, g_bike.yaw);
        part(0.0f, 0.34f,  0.68f, 0.14f, 0.68f, 0.68f, PAINT_BIKE, g_bike.yaw);
        part(0.0f, 0.56f, -0.15f, 0.10f, 0.10f, 0.95f, PAINT_BIKE, g_bike.yaw);
        part(0.0f, 0.52f, -0.35f, 0.08f, 0.42f, 0.08f, PAINT_BIKE, g_bike.yaw);
        part(0.0f, 0.54f,  0.42f, 0.09f, 0.46f, 0.09f, PAINT_BIKE, g_bike.yaw);
        part(0.0f, 0.78f, -0.38f, 0.20f, 0.09f, 0.32f, PAINT_BIKE, g_bike.yaw);
        part(0.0f, 0.84f,  0.44f, 0.07f, 0.34f, 0.07f, PAINT_BIKE, g_bike.yaw);
        part(0.0f, 1.00f,  0.44f, 0.68f, 0.07f, 0.07f, PAINT_BIKE, g_bike.yaw);
    g_paint_style = PAINT_LEO_PANTS;
    tyra_glue_draw_box(g_player.x - 0.16f, py + 0.22f, g_player.z, 0.18f, 0.44f, 0.24f, g_player.yaw);
    tyra_glue_draw_box(g_player.x + 0.16f, py + 0.22f, g_player.z, 0.18f, 0.44f, 0.24f, g_player.yaw);
    tyra_glue_draw_box(g_player.x - 0.16f, py + 0.68f, g_player.z, 0.20f, 0.52f, 0.22f, g_player.yaw);
    tyra_glue_draw_box(g_player.x + 0.16f, py + 0.68f, g_player.z, 0.20f, 0.52f, 0.22f, g_player.yaw);
    g_paint_style = PAINT_LEO_SHIRT;
    tyra_glue_draw_box(g_player.x,          py + 1.28f, g_player.z, 0.52f, 0.58f, 0.28f, g_player.yaw);
    tyra_glue_draw_box(g_player.x - 0.36f, py + 1.22f, g_player.z, 0.14f, 0.48f, 0.16f, g_player.yaw);
    tyra_glue_draw_box(g_player.x + 0.36f, py + 1.22f, g_player.z, 0.14f, 0.48f, 0.16f, g_player.yaw);
    tyra_glue_draw_box(g_player.x,          py + 1.76f, g_player.z, 0.30f, 0.32f, 0.30f, g_player.yaw);
}
void tyra_glue_begin_frame() {
g_tri_count=0; g_frame_open=true;
tyra_glue_set_camera(g_player.x,g_player.y,g_player.z,g_player.on_bike?g_bike.yaw:g_player.yaw);
g_paint_style=(g_zone==ZONE_ALLEY)?PAINT_ALLEY_SKY:PAINT_SKY;
tyra_glue_draw_ground_strip(-220,g_player.z-40,220,g_player.z+260,65);
if (g_zone==ZONE_ALLEY) {
    g_paint_style=PAINT_SIDEWALK; tyra_glue_draw_ground_strip(-6,g_player.z-20,6,g_player.z+70,0);
    g_paint_style=PAINT_ALLEY_WALL; tyra_glue_draw_box(-5.5f,5.5f,g_player.z+25,2,11,90,0); tyra_glue_draw_box(5.5f,5.5f,g_player.z+25,2,11,90,0);
} else draw_sun_city();
float py=g_player.y+(g_player.on_bike?0.55f:0);
draw_bike_and_leo(py);
}
extern "C" {
int RotateThreadReadyQueue(int prio);
}
void tyra_glue_end_frame() {
  if (!g_frame_open) return;
  
  if (gsGlobal) {
gsKit_clear(gsGlobal, GS_SETREG_RGBAQ(0x28, 0x58, 0x98, 0x80, 0x00));
}
if (gsGlobal && g_tri_count > 0) {
    for (int i = 0; i < g_tri_count - 1; ++i) {
      for (int j = i + 1; j < g_tri_count; ++j) {
        if (g_tri_queue[j].depth > g_tri_queue[i].depth) {
          ScreenTri tmp = g_tri_queue[i];
          g_tri_queue[i] = g_tri_queue[j];
          g_tri_queue[j] = tmp;
        }
      }
    }
    gsKit_prim_triangle_3d(gsGlobal, 320.0f, 80.0f, 1, 140.0f, 380.0f, 1, 500.0f, 380.0f, 1, GS_SETREG_RGBAQ(0xE0, 0x20, 0x20, 0x80, 0x00));
      for (int i = 0; i < g_tri_count; ++i) {
      const ScreenTri &t = g_tri_queue[i];
      const u64 rgbaq = GS_SETREG_RGBAQ(t.color.r, t.color.g, t.color.b, t.color.a, 0x00);
      gsKit_prim_triangle_3d(
          gsGlobal,
          t.x0, t.y0, 1 + (int)(((t.z0 - g_cam.near_z) / (g_cam.far_z - g_cam.near_z)) * 65530.0f),
          t.x1, t.y1, 1 + (int)(((t.z1 - g_cam.near_z) / (g_cam.far_z - g_cam.near_z)) * 65530.0f),
          t.x2, t.y2, 1 + (int)(((t.z2 - g_cam.near_z) / (g_cam.far_z - g_cam.near_z)) * 65530.0f),
          rgbaq
      );
    }
    static int s_dbg = 0; if ((s_dbg++ % 60) == 0) printf("[GS] tris=%d\n", g_tri_count);
    gsKit_queue_exec(gsGlobal);
    gsKit_sync_flip(gsGlobal);
    g_tri_count = 0;
  }
g_frame_open = false;
  RotateThreadReadyQueue(0);
}
void tyra_glue_log(const char* msg) { printf("%s\n", msg); }

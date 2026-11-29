/*
 *  ps3mio: "ring" widget - a hollow circular progress indicator.
 *
 *    widget(ring, { fill: 0.4; color1: [0.48, 0.36, 0.96]; });
 *
 *  fill (0 .. 1) is how much of the circle is filled. The filled arc turns once per second
 *  (so the user can see the application is alive); a faint full circle is drawn behind it.
 *
 *  Modelled on glw_bar.c and glw_throbber.c (GPL-3.0, like Movian itself).
 */
#include <math.h>
#include "glw.h"
#include "glw_renderer.h"

#define RING_SEGS  72
#define RING_INNER 0.84f

typedef struct glw_ring {
  glw_t w;

  float gr_fill;
  float gr_col[3];
  float gr_built_fill;
  int gr_colset;

  glw_renderer_t gr_track;
  glw_renderer_t gr_arc;

} glw_ring_t;

static uint16_t ring_idx[6 * RING_SEGS];
static int ring_idx_done;

static void
ring_make_indices(void)
{
  int i;
  if(ring_idx_done)
    return;
  for(i = 0; i < RING_SEGS; i++) {
    ring_idx[i * 6 + 0] = 2 * i;
    ring_idx[i * 6 + 1] = 2 * i + 1;
    ring_idx[i * 6 + 2] = 2 * i + 2;
    ring_idx[i * 6 + 3] = 2 * i + 1;
    ring_idx[i * 6 + 4] = 2 * i + 3;
    ring_idx[i * 6 + 5] = 2 * i + 2;
  }
  ring_idx_done = 1;
}

/* arc from 0 degrees (top) clockwise by sweep degrees */
static void
ring_set_arc(glw_renderer_t *r, float sweep, const float *col)
{
  int i;
  for(i = 0; i <= RING_SEGS; i++) {
    float a = (sweep * (float)i / (float)RING_SEGS) * (float)M_PI / 180.0f;
    float s = sinf(a), c = cosf(a);
    glw_renderer_vtx_pos(r, 2 * i,     s, c, 0.0f);
    glw_renderer_vtx_pos(r, 2 * i + 1, s * RING_INNER, c * RING_INNER, 0.0f);
    glw_renderer_vtx_col(r, 2 * i,     col[0], col[1], col[2], 1.0f);
    glw_renderer_vtx_col(r, 2 * i + 1, col[0], col[1], col[2], 1.0f);
  }
}

static void
glw_ring_dtor(glw_t *w)
{
  glw_ring_t *g = (glw_ring_t *)w;
  if(glw_renderer_initialized(&g->gr_track))
    glw_renderer_free(&g->gr_track);
  if(glw_renderer_initialized(&g->gr_arc))
    glw_renderer_free(&g->gr_arc);
}

static void
glw_ring_layout(glw_t *w, const glw_rctx_t *rc)
{
  glw_ring_t *g = (glw_ring_t *)w;
  float fill;

  if(w->glw_alpha < GLW_ALPHA_EPSILON)
    return;

  if(!g->gr_colset) {
    g->gr_col[0] = 0.48f;
    g->gr_col[1] = 0.36f;
    g->gr_col[2] = 0.96f;
    g->gr_colset = 1;
  }

  ring_make_indices();

  if(!glw_renderer_initialized(&g->gr_track)) {
    glw_renderer_init(&g->gr_track, 2 * (RING_SEGS + 1), 2 * RING_SEGS, ring_idx);
    glw_renderer_init(&g->gr_arc,   2 * (RING_SEGS + 1), 2 * RING_SEGS, ring_idx);
    ring_set_arc(&g->gr_track, 360.0f, g->gr_col);
    g->gr_built_fill = -1;
  }

  fill = g->gr_fill;
  if(fill < 0.015f)
    fill = 0.015f;
  if(fill > 1.0f)
    fill = 1.0f;

  if(g->gr_built_fill != fill) {
    ring_set_arc(&g->gr_arc, 360.0f * fill, g->gr_col);
    g->gr_built_fill = fill;
  }

  glw_need_refresh(w->glw_root, 0);   /* keep animating */
}

static void
glw_ring_render(glw_t *w, const glw_rctx_t *rc)
{
  glw_ring_t *g = (glw_ring_t *)w;
  glw_rctx_t rc0, rc1;
  float a = rc->rc_alpha * w->glw_alpha;
  float turn;

  if(a < GLW_ALPHA_EPSILON || !glw_renderer_initialized(&g->gr_arc))
    return;

  rc0 = *rc;
  glw_scale_to_aspect(&rc0, 1.0f);

  glw_renderer_draw(&g->gr_track, w->glw_root, &rc0,
                    NULL, NULL, NULL, NULL, a * 0.25f, 0, NULL);

  /* one full turn per second */
  turn = (float)(w->glw_root->gr_time_sec - floor(w->glw_root->gr_time_sec)) * 360.0f;
  rc1 = rc0;
  glw_Rotatef(&rc1, -turn, 0.0f, 0.0f, 1.0f);
  glw_renderer_draw(&g->gr_arc, w->glw_root, &rc1,
                    NULL, NULL, NULL, NULL, a, 0, NULL);
}

static int
glw_ring_set_float(glw_t *w, glw_attribute_t attrib, float value,
                   glw_style_t *gs)
{
  glw_ring_t *g = (glw_ring_t *)w;

  switch(attrib) {
  case GLW_ATTRIB_FILL:
    if(value > 1.0f)
      value = 1.0f;
    if(value < 0.0f)
      value = 0.0f;
    if(g->gr_fill == value)
      return 0;
    g->gr_fill = value;
    return w->glw_flags & GLW_ACTIVE ? GLW_REFRESH_LAYOUT_ONLY : 0;

  default:
    return -1;
  }
}

static int
glw_ring_set_float3(glw_t *w, glw_attribute_t attrib, const float *vector,
                    glw_style_t *gs)
{
  glw_ring_t *g = (glw_ring_t *)w;

  switch(attrib) {
  case GLW_ATTRIB_COLOR1:
    if(!glw_attrib_set_float3_clamped(g->gr_col, vector))
      return 0;
    g->gr_colset = 1;
    if(glw_renderer_initialized(&g->gr_track)) {
      ring_set_arc(&g->gr_track, 360.0f, g->gr_col);
      g->gr_built_fill = -1;
    }
    return 1;

  default:
    return -1;
  }
}

static glw_class_t glw_ring = {
  .gc_name = "ring",
  .gc_instance_size = sizeof(glw_ring_t),
  .gc_render = glw_ring_render,
  .gc_layout = glw_ring_layout,
  .gc_dtor = glw_ring_dtor,
  .gc_set_float = glw_ring_set_float,
  .gc_set_float3 = glw_ring_set_float3,
};

GLW_REGISTER_CLASS(glw_ring);

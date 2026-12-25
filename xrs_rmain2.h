/*
Copyright (C) 2026 xonotic-rs contributors

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

*/
// xonotic-rs: crates/xrs/src/rmain2, what gl_rmain.c does once or a few times per frame, and choosing shader programs.
// Include after quakedef.h, r_shadow.h, xrs_material.h and xrs_rmain.h, only with XRS_RUST. Used by gl_rmain.c only.
// Each record has the engine variables and functions one module uses, in the same order as Env there.

#ifndef XRS_RMAIN2_H
#define XRS_RMAIN2_H

/// rmain2/program.rs
typedef struct xrs_program_env_s
{
	const xrs_material_env_t *material;
	struct r_glsl_permutation_s **current;
	struct r_glsl_permutation_s *(*hash)[256];
	memexpandablearray_t *records;
	void *(*allocrecord)(memexpandablearray_t *l);
	void (*announce)(unsigned int mode, uint64_t permutation);
	void (*compile)(struct r_glsl_permutation_s *p, unsigned int mode, uint64_t permutation);
	void *useprogram; ///< address of the function pointer
	const float *modelviewprojection;
	const float *modelview;
	const double *clienttime;
	const int *glslgamma2d;
	const qbool *srgb2d;
	const qbool *trivialgamma;
	const matrix4x4_t *viewmatrix;
}
xrs_program_env_t;

void xrs_program_select(const xrs_program_env_t *env, unsigned int mode, uint64_t permutation);
void xrs_program_generic(const xrs_program_env_t *env, rtexture_t *t, qbool usegamma, qbool notrippy, qbool suppresstexalpha);
void xrs_program_depth(const xrs_program_env_t *env, qbool notrippy, qbool depthrgb, qbool skeletal);
void xrs_program_deferredlight(const xrs_program_env_t *env, const rtlight_t *rtlight);

#define XRS_RMAIN2_LAYOUT(cond) _Static_assert(sizeof(void *) != 8 || (cond), "layout crates/xrs/src/rmain2 relies on")
XRS_RMAIN2_LAYOUT(sizeof(xrs_program_env_t) == 15 * 8);
XRS_RMAIN2_LAYOUT(offsetof(rtlight_t, currentcolor) == 288 && offsetof(rtlight_t, currentcubemap) == 312);
_Static_assert(SHADERMODE_DEPTH_OR_SHADOW == 2 && SHADERMODE_DEFERREDLIGHTSOURCE == 16 && SHADERMODE_COUNT == 17 && SHADERPERMUTATION_COUNT == 32, "rmain2/program.rs has these");
_Static_assert(SHADERPERMUTATION_VIEWTINT == (1u << 2) && SHADERPERMUTATION_GAMMARAMPS == (1u << 9), "rmain2/program.rs has these");

#endif

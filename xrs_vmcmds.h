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

// xonotic-rs: the builtins that all QuakeC programs share are crates/xrs/src/vmcmds where they do real work. This is the
// C side of it: what the Rust exports, and what it uses of the engine. Only for XRS_RUST, from prvm_cmds.h.

#ifndef XRS_VMCMDS_H
#define XRS_VMCMDS_H

// Env in vmcmds/vm.rs, defined in prvm_cmds.c
typedef struct xrs_vmcmds_env_s
{
	prvm_prog_t *server;
	prvm_prog_t *client;

	int *num_tokens;
	int *tokens;
	int *tokens_start;
	int *tokens_end;
	char *tokenize_string;
	char *com_token;
	unsigned *com_token_len;

	const cvar_t *developer_extra;

	void (*warning)(prvm_prog_t *prog, const char *fmt, ...);
	void (*dprintf)(const char *fmt, ...);
	void (*truncated)(const char *func, size_t dsize, const char *dst);
	unsigned int (*edict_error)(prvm_prog_t *prog, unsigned int n, const char *filename, int fileline);
	void *(*alloc)(mempool_t *pool, void *data, size_t size, size_t alignment, const char *filename, int fileline);
	void (*free)(void *data, const char *filename, int fileline);
	cvar_t *(*find_cvar)(cvar_state_t *cvars, const char *var_name, unsigned neededflags);
	qfile_t *(*open_data)(const char *filename);
	int (*close)(qfile_t *file);
	model_t *(*server_model)(prvm_edict_t *ed);
	model_t *(*client_model)(prvm_edict_t *ed);
	void (*server_matrix)(prvm_prog_t *prog, prvm_edict_t *ent, matrix4x4_t *out, qbool viewmatrix);
	void (*client_matrix)(prvm_prog_t *prog, prvm_edict_t *ent, matrix4x4_t *out, qbool viewmatrix);
	void (*framegroupblend)(prvm_prog_t *prog, framegroupblend_t *framegroupblend, const prvm_edict_t *ed);
	void (*frameblend)(frameblend_t *frameblend, const framegroupblend_t *framegroupblend, const model_t *model, double curtime);
	void (*update_skeleton)(prvm_prog_t *prog, prvm_edict_t *ed, const model_t *edmodel, const frameblend_t *frameblend);
}
xrs_vmcmds_env_t;

extern const xrs_vmcmds_env_t xrs_vmcmds_env;

void xrs_vmstr_truncated(const char *func, size_t dsize, const char *dst); // common.c
size_t xrs_vm_varstring(prvm_prog_t *prog, int first, char *out, size_t outsize);
#define VM_VarString xrs_vm_varstring

// the builtins: the tables point straight at them
void xrs_vm_find(prvm_prog_t *prog);
#define VM_find xrs_vm_find
void xrs_vm_findfloat(prvm_prog_t *prog);
#define VM_findfloat xrs_vm_findfloat
void xrs_vm_findflags(prvm_prog_t *prog);
#define VM_findflags xrs_vm_findflags
void xrs_vm_findchain(prvm_prog_t *prog);
#define VM_findchain xrs_vm_findchain
void xrs_vm_findchainfloat(prvm_prog_t *prog);
#define VM_findchainfloat xrs_vm_findchainfloat
void xrs_vm_findchainflags(prvm_prog_t *prog);
#define VM_findchainflags xrs_vm_findchainflags
void xrs_vm_nextent(prvm_prog_t *prog);
#define VM_nextent xrs_vm_nextent
void xrs_vm_tokenize(prvm_prog_t *prog);
#define VM_tokenize xrs_vm_tokenize
void xrs_vm_tokenize_console(prvm_prog_t *prog);
#define VM_tokenize_console xrs_vm_tokenize_console
void xrs_vm_strcat(prvm_prog_t *prog);
#define VM_strcat xrs_vm_strcat
void xrs_vm_strlen(prvm_prog_t *prog);
#define VM_strlen xrs_vm_strlen
void xrs_vm_cvar(prvm_prog_t *prog);
#define VM_cvar xrs_vm_cvar
void xrs_vm_cvar_string(prvm_prog_t *prog);
#define VM_cvar_string xrs_vm_cvar_string
void xrs_vm_cvar_defstring(prvm_prog_t *prog);
#define VM_cvar_defstring xrs_vm_cvar_defstring
void xrs_vm_cvar_description(prvm_prog_t *prog);
#define VM_cvar_description xrs_vm_cvar_description
void xrs_vm_fgets(prvm_prog_t *prog);
#define VM_fgets xrs_vm_fgets
void xrs_vm_bufstr_get(prvm_prog_t *prog);
#define VM_bufstr_get xrs_vm_bufstr_get
void xrs_vm_bufstr_set(prvm_prog_t *prog);
#define VM_bufstr_set xrs_vm_bufstr_set
void xrs_vm_bufstr_add(prvm_prog_t *prog);
#define VM_bufstr_add xrs_vm_bufstr_add
void xrs_vm_bufstr_free(prvm_prog_t *prog);
#define VM_bufstr_free xrs_vm_bufstr_free
void xrs_vm_buf_loadfile(prvm_prog_t *prog);
#define VM_buf_loadfile xrs_vm_buf_loadfile
void xrs_vm_buf_cvarlist(prvm_prog_t *prog);
#define VM_buf_cvarlist xrs_vm_buf_cvarlist
void xrs_vm_getsurfacenumpoints(prvm_prog_t *prog);
#define VM_getsurfacenumpoints xrs_vm_getsurfacenumpoints
void xrs_vm_getsurfacepoint(prvm_prog_t *prog);
#define VM_getsurfacepoint xrs_vm_getsurfacepoint
void xrs_vm_getsurfacepointattribute(prvm_prog_t *prog);
#define VM_getsurfacepointattribute xrs_vm_getsurfacepointattribute
void xrs_vm_getsurfacenormal(prvm_prog_t *prog);
#define VM_getsurfacenormal xrs_vm_getsurfacenormal
void xrs_vm_getsurfacetexture(prvm_prog_t *prog);
#define VM_getsurfacetexture xrs_vm_getsurfacetexture
void xrs_vm_getsurfacenearpoint(prvm_prog_t *prog);
#define VM_getsurfacenearpoint xrs_vm_getsurfacenearpoint
void xrs_vm_getsurfaceclippedpoint(prvm_prog_t *prog);
#define VM_getsurfaceclippedpoint xrs_vm_getsurfaceclippedpoint
void xrs_vm_getsurfacenumtriangles(prvm_prog_t *prog);
#define VM_getsurfacenumtriangles xrs_vm_getsurfacenumtriangles
void xrs_vm_getsurfacetriangle(prvm_prog_t *prog);
#define VM_getsurfacetriangle xrs_vm_getsurfacetriangle

#endif

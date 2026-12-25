/*
Copyright (C) 1996-1997 Id Software, Inc.
Copyright (C) 2000-2021 DarkPlaces contributors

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
// cvar.c -- dynamic variable tracking

#include "quakedef.h"

const char *cvar_dummy_description = "custom cvar";
static const char *cvar_null_string = "";

cvar_state_t cvars_all;
cvar_state_t cvars_null;

#ifdef XRS_RUST
// xonotic-rs: the hash table, the lists and the values are crates/xrs/src/cmdcvar/. What calls into the rest of the
// engine (callbacks, notifications, autocvars) and the allocations stay here.
cvar_t *xrs_cvar_find(cvar_state_t *cvars, const char *var_name, unsigned neededflags);
cvar_t *xrs_cvar_find_after(cvar_state_t *cvars, const char *prev_var_name, unsigned neededflags);
float xrs_cvar_value_or(cvar_state_t *cvars, const char *var_name, float def, unsigned neededflags);
const char *xrs_cvar_complete_variable(const cvar_state_t *cvars, const char *partial, unsigned neededflags);
int xrs_cvar_complete_count(const cvar_state_t *cvars, const char *partial, unsigned neededflags);
const char **xrs_cvar_complete_list(const cvar_state_t *cvars, const char *partial, unsigned neededflags);
void xrs_cvar_complete_print(const cvar_state_t *cvars, const char *partial, unsigned neededflags);
void xrs_cvar_print_help(const cvar_t *cvar, const char *name, qbool full);
void xrs_cvar_parse_vector(const char *s, float *out);
void xrs_cvar_register_virtual(cvar_state_t *cvars, const cmd_state_t *cmd, cvar_t *variable, const char *name);
void xrs_cvar_register(cvar_state_t *cvars, const cmd_state_t *cmd, cvar_t *variable);
void xrs_cvar_write_variables(const cvar_state_t *cvars, qfile_t *f);
void xrs_cvar_list(const cmd_state_t *cmd);
void xrs_cvar_set_quick(cvar_t *var, const char *value);
void xrs_cvar_set(cvar_state_t *cvars, const char *var_name, const char *value);
void xrs_cvar_set_value_quick(cvar_t *var, float value);
void xrs_cvar_set_value(cvar_state_t *cvars, const char *var_name, float value);
cvar_t *xrs_cvar_get(cvar_state_t *cvars, const cmd_state_t *cmd, const char *name, const char *value, unsigned flags, const char *description);
qbool xrs_cvar_readonly(const cvar_t *var, const char *cmd_name);
qbool xrs_cvar_command(cmd_state_t *cmd);
void xrs_cvar_unlock_defaults(cvar_state_t *cvars);
void xrs_cvar_lock_defaults(cvar_state_t *cvars);
void xrs_cvar_save_init_state(cvar_state_t *cvars);
void xrs_cvar_restore_init_state(cvar_state_t *cvars);
void xrs_cvar_reset_to_defaults(cvar_state_t *cvars, int which);
void xrs_cvar_set_f(cmd_state_t *cmd, const cmd_state_t *local, qbool archive);
void xrs_cvar_del_f(const cmd_state_t *cmd);
// called from there
void xrs_cvar_changed(cvar_t *var);
void *xrs_cvar_alloc(size_t size);
void *xrs_cvar_alloc_node(size_t size);
void *xrs_cvar_alloc_list(size_t size);
void *xrs_cvar_realloc(void *data, size_t size);
void xrs_cvar_free(void *data);
const char *xrs_cvar_isautocvar(cvar_t *var);

// the structs and constants the Rust side mirrors (cmdcvar/types.rs, sys.rs)
#define XRS_CVAR_LAYOUT(cond) _Static_assert(sizeof(void *) != 8 || (cond), "layout crates/xrs/src/cmdcvar relies on")
XRS_CVAR_LAYOUT(sizeof(cvar_t) == 128 && offsetof(cvar_t, name) == 8 && offsetof(cvar_t, string) == 16 && offsetof(cvar_t, description) == 24 && offsetof(cvar_t, integer) == 32 && offsetof(cvar_t, value) == 36 && offsetof(cvar_t, defstring) == 56);
XRS_CVAR_LAYOUT(offsetof(cvar_t, aliases) == 72 && offsetof(cvar_t, aliases_size) == 80 && offsetof(cvar_t, initstring) == 88 && offsetof(cvar_t, globaldefindex) == 96 && offsetof(cvar_t, globaldefindex_stringno) == 108 && offsetof(cvar_t, next) == 120);
XRS_CVAR_LAYOUT(offsetof(cvar_hash_t, cvar) == 0 && offsetof(cvar_hash_t, next) == 8 && offsetof(cvar_hash_t, namelen) == 16 && offsetof(cvar_hash_t, name) == 20);
XRS_CVAR_LAYOUT(sizeof(cvar_state_t) == 8 + 8 * 65536 && offsetof(cvar_state_t, vars) == 0 && offsetof(cvar_state_t, hashtable) == 8);
_Static_assert(CVAR_HASHSIZE == 65536 && MAX_INPUTLINE == 16384 && PRVM_PROG_MAX == 3 && sizeof(vec_t) == 4, "sizes crates/xrs/src/cmdcvar relies on");
_Static_assert(CF_ARCHIVE == 1u<<5 && CF_READONLY == 1u<<6 && CF_PERSISTENT == 1u<<10 && CF_PRIVATE == 1u<<11 && CF_REGISTERED == 1u<<29 && CF_DEFAULTSET == 1u<<30 && CF_ALLOCATED == 1u<<31, "flags crates/xrs/src/cmdcvar relies on");

// the engine's allocator for the Rust side
void *xrs_cvar_alloc(size_t size)
{
	return Z_Malloc(size);
}
void *xrs_cvar_alloc_node(size_t size)
{
	return _Mem_Alloc(zonemempool, NULL, size, 64, __FILE__, __LINE__);
}
void *xrs_cvar_alloc_list(size_t size)
{
	return Mem_Alloc(tempmempool, size);
}
void *xrs_cvar_realloc(void *data, size_t size)
{
	return Z_Realloc(data, size);
}
void xrs_cvar_free(void *data)
{
	Z_Free(data);
}
#endif // XRS_RUST

/*
============
Cvar_FindVar
============
*/
#ifndef XRS_RUST
cvar_t *Cvar_FindVar(cvar_state_t *cvars, const char *var_name, unsigned neededflags)
{
	unsigned hashindex;
	cvar_hash_t *hash;

	// use hash lookup to minimize search time
	hashindex = CRC_Block((const unsigned char *)var_name, strlen(var_name)) % CVAR_HASHSIZE;
	for (hash = cvars->hashtable[hashindex];hash;hash = hash->next)
		if (!strcmp (var_name, hash->cvar->name) && (hash->cvar->flags & neededflags))
			return hash->cvar;
		else
			for (char **alias = hash->cvar->aliases; alias && *alias; alias++)
				if (!strcmp (var_name, *alias) && (hash->cvar->flags & neededflags))
					return hash->cvar;
	return NULL;
}
#else
cvar_t *Cvar_FindVar(cvar_state_t *cvars, const char *var_name, unsigned neededflags)
{
	return xrs_cvar_find(cvars, var_name, neededflags);
}
#endif // XRS_RUST

#ifndef XRS_RUST
cvar_t *Cvar_FindVarAfter(cvar_state_t *cvars, const char *prev_var_name, unsigned neededflags)
{
	cvar_t *var;

	if (*prev_var_name)
	{
		var = Cvar_FindVar(cvars, prev_var_name, neededflags);
		if (!var)
			return NULL;
		var = var->next;
	}
	else
		var = cvars->vars;

	// search for the next cvar matching the needed flags
	while (var)
	{
		if (var->flags & neededflags)
			break;
		var = var->next;
	}
	return var;
}

/**
 * Returns a pointer to the pointer stored in hashtable[] (or the one it links to)
 * because we'll need to update that when deleting a cvar as other cvar(s) may share its hashindex.
 */
static cvar_hash_t **Cvar_FindVarLink(cvar_state_t *cvars, const char *var_name, cvar_t **prev_alpha, unsigned neededflags)
{
	unsigned hashindex;
	cvar_t *cvar;
	cvar_hash_t **hashlinkptr;

	// use hash lookup to minimize search time
	hashindex = CRC_Block((const unsigned char *)var_name, strlen(var_name)) % CVAR_HASHSIZE;
	if(prev_alpha) *prev_alpha = NULL;
	hashlinkptr = &cvars->hashtable[hashindex];
	for (hashlinkptr = &cvars->hashtable[hashindex]; *hashlinkptr; hashlinkptr = &(*hashlinkptr)->next)
	{
		cvar = (*hashlinkptr)->cvar;
		if (!strcmp (var_name, cvar->name) && (cvar->flags & neededflags))
			goto match;
		else
			for (char **alias = cvar->aliases; alias && *alias; alias++)
				if (!strcmp (var_name, *alias) && (cvar->flags & neededflags))
					goto match;
	}
	return NULL;

match:
	if(!prev_alpha || cvar == cvars->vars)
		return hashlinkptr;
	*prev_alpha = cvars->vars;
	// if prev_alpha happens to become NULL then there has been some inconsistency elsewhere
	// already - should I still insert '*prev_alpha &&' in the loop?
	while((*prev_alpha)->next != cvar)
		*prev_alpha = (*prev_alpha)->next;
	return hashlinkptr;
}
#else
cvar_t *Cvar_FindVarAfter(cvar_state_t *cvars, const char *prev_var_name, unsigned neededflags)
{
	return xrs_cvar_find_after(cvars, prev_var_name, neededflags);
}
#endif // XRS_RUST

/*
============
Cvar_VariableValue
============
*/
#ifndef XRS_RUST
float Cvar_VariableValueOr(cvar_state_t *cvars, const char *var_name, float def, unsigned neededflags)
{
	cvar_t *var;

	var = Cvar_FindVar(cvars, var_name, neededflags);
	if (!var)
		return def;
	return atof (var->string);
}
#else
float Cvar_VariableValueOr(cvar_state_t *cvars, const char *var_name, float def, unsigned neededflags)
{
	return xrs_cvar_value_or(cvars, var_name, def, neededflags);
}
#endif // XRS_RUST

float Cvar_VariableValue(cvar_state_t *cvars, const char *var_name, unsigned neededflags)
{
	return Cvar_VariableValueOr(cvars, var_name, 0, neededflags);
}

/*
============
Cvar_VariableString
============
*/
const char *Cvar_VariableStringOr(cvar_state_t *cvars, const char *var_name, const char *def, unsigned neededflags)
{
	cvar_t *var;

	var = Cvar_FindVar(cvars, var_name, neededflags);
	if (!var)
		return def;
	return var->string;
}

const char *Cvar_VariableString(cvar_state_t *cvars, const char *var_name, unsigned neededflags)
{
	return Cvar_VariableStringOr(cvars, var_name, cvar_null_string, neededflags);
}

/*
============
Cvar_VariableDefString
============
*/
const char *Cvar_VariableDefString(cvar_state_t *cvars, const char *var_name, unsigned neededflags)
{
	cvar_t *var;

	var = Cvar_FindVar(cvars, var_name, neededflags);
	if (!var)
		return cvar_null_string;
	return var->defstring;
}

/*
============
Cvar_VariableDescription
============
*/
const char *Cvar_VariableDescription(cvar_state_t *cvars, const char *var_name, unsigned neededflags)
{
	cvar_t *var;

	var = Cvar_FindVar(cvars, var_name, neededflags);
	if (!var)
		return cvar_null_string;
	return var->description;
}


#ifndef XRS_RUST
/*
============
Cvar_CompleteVariable
============
*/
const char *Cvar_CompleteVariable(cvar_state_t *cvars, const char *partial, unsigned neededflags)
{
	cvar_t		*cvar;
	size_t		len;

	len = strlen(partial);

	if (!len)
		return NULL;

// check functions
	for (cvar=cvars->vars ; cvar ; cvar=cvar->next)
		if (!strncasecmp (partial,cvar->name, len) && (cvar->flags & neededflags))
			return cvar->name;

	return NULL;
}


/*
	CVar_CompleteCountPossible

	New function for tab-completion system
	Added by EvilTypeGuy
	Thanks to Fett erich@heintz.com

*/
int Cvar_CompleteCountPossible(cvar_state_t *cvars, const char *partial, unsigned neededflags)
{
	cvar_t	*cvar;
	size_t	len;
	int		h;

	h = 0;
	len = strlen(partial);

	if (!len)
		return	0;

	// Loop through the cvars and count all possible matches
	for (cvar = cvars->vars; cvar; cvar = cvar->next)
		if (!strncasecmp(partial, cvar->name, len) && (cvar->flags & neededflags))
			h++;
		else
			for (char **alias = cvar->aliases; alias && *alias; alias++)
				if (!strncasecmp(partial, *alias, len) && (cvar->flags & neededflags))
					h++;
		
	return h;
}

/*
	CVar_CompleteBuildList

	New function for tab-completion system
	Added by EvilTypeGuy
	Thanks to Fett erich@heintz.com
	Thanks to taniwha

*/
const char **Cvar_CompleteBuildList(cvar_state_t *cvars, const char *partial, unsigned neededflags)
{
	const cvar_t *cvar;
	size_t len = 0;
	size_t bpos = 0;
	size_t sizeofbuf = (Cvar_CompleteCountPossible(cvars, partial, neededflags) + 1) * sizeof(const char *);
	const char **buf;

	len = strlen(partial);
	buf = (const char **)Mem_Alloc(tempmempool, sizeofbuf + sizeof(const char *));
	// Loop through the alias list and print all matches
	for (cvar = cvars->vars; cvar; cvar = cvar->next)
		if (!strncasecmp(partial, cvar->name, len) && (cvar->flags & neededflags))
			buf[bpos++] = cvar->name;
		else
			for (char **alias = cvar->aliases; alias && *alias; alias++)
				if (!strncasecmp(partial, *alias, len) && (cvar->flags & neededflags))
					buf[bpos++] = *alias;
		

	buf[bpos] = NULL;
	return buf;
}

void Cvar_PrintHelp(cvar_t *cvar, const char *name, qbool full)
{
	// Aliases are purple, cvars are yellow
	if (strcmp(cvar->name, name))
		Con_Printf("^6%s^7 (alias of ^3%s^7)", name, cvar->name);
	else
		Con_Printf("^3%s^7", name);
	Con_Printf(" is \"%s^7\" [\"%s^7\"]", ((cvar->flags & CF_PRIVATE) ? "********"/*hunter2*/ : cvar->string), cvar->defstring);
	if (full)
		Con_Printf(" %s", cvar->description);
	Con_Print("\n");
}

// written by LadyHavoc
void Cvar_CompleteCvarPrint(cvar_state_t *cvars, const char *partial, unsigned neededflags)
{
	cvar_t *cvar;
	size_t len = strlen(partial);
	// Loop through the command list and print all matches
	for (cvar = cvars->vars; cvar; cvar = cvar->next)
		if (!strncasecmp(partial, cvar->name, len) && (cvar->flags & neededflags))
			Cvar_PrintHelp(cvar, cvar->name, true);
		else
			for (char **alias = cvar->aliases; alias && *alias; alias++)
				if (!strncasecmp (partial, *alias, len) && (cvar->flags & neededflags))
					Cvar_PrintHelp(cvar, *alias, true);

		
}
#else
const char *Cvar_CompleteVariable(cvar_state_t *cvars, const char *partial, unsigned neededflags)
{
	return xrs_cvar_complete_variable(cvars, partial, neededflags);
}

int Cvar_CompleteCountPossible(cvar_state_t *cvars, const char *partial, unsigned neededflags)
{
	return xrs_cvar_complete_count(cvars, partial, neededflags);
}

const char **Cvar_CompleteBuildList(cvar_state_t *cvars, const char *partial, unsigned neededflags)
{
	return xrs_cvar_complete_list(cvars, partial, neededflags);
}

void Cvar_PrintHelp(cvar_t *cvar, const char *name, qbool full)
{
	xrs_cvar_print_help(cvar, name, full);
}

void Cvar_CompleteCvarPrint(cvar_state_t *cvars, const char *partial, unsigned neededflags)
{
	xrs_cvar_complete_print(cvars, partial, neededflags);
}
#endif // XRS_RUST

/// Check if a cvar is held by some progs
/// in which case its name is returned, otherwise NULL.
static const char *Cvar_IsAutoCvar(cvar_t *var)
{
	int i;
	prvm_prog_t *prog;
	for (i = 0;i < PRVM_PROG_MAX;i++)
	{
		prog = &prvm_prog_list[i];
		if (prog->loaded && var->globaldefindex[i] >= 0)
			return prog->name;
	}
	return NULL;
}
#ifdef XRS_RUST
const char *xrs_cvar_isautocvar(cvar_t *var)
{
	return Cvar_IsAutoCvar(var);
}
#endif

/// we assume that prog is already set to the target progs
static void Cvar_UpdateAutoCvar(cvar_t *var)
{
	int i;
#ifndef XRS_RUST
	int j;
	const char *s;
#endif
	vec3_t v;
	prvm_prog_t *prog;
	for (i = 0;i < PRVM_PROG_MAX;i++)
	{
		prog = &prvm_prog_list[i];
		if (prog->loaded && var->globaldefindex[i] >= 0)
		{
			// MUST BE SYNCED WITH prvm_edict.c PRVM_Prog_Load
			switch(prog->globaldefs[var->globaldefindex[i]].type & ~DEF_SAVEGLOBAL)
			{
			case ev_float:
				PRVM_GLOBALFIELDFLOAT(prog->globaldefs[var->globaldefindex[i]].ofs) = var->value;
				break;
			case ev_vector:
#ifdef XRS_RUST
				xrs_cvar_parse_vector(var->string, v);
#else
				s = var->string;
				VectorClear(v);
				for (j = 0;j < 3;j++)
				{
					while (*s && ISWHITESPACE(*s))
						s++;
					if (!*s)
						break;
					v[j] = atof(s);
					while (!ISWHITESPACE(*s))
						s++;
					if (!*s)
						break;
				}
#endif
				VectorCopy(v, PRVM_GLOBALFIELDVECTOR(prog->globaldefs[var->globaldefindex[i]].ofs));
				break;
			case ev_string:
				PRVM_ChangeEngineString(prog, var->globaldefindex_stringno[i], var->string);
				PRVM_GLOBALFIELDSTRING(prog->globaldefs[var->globaldefindex[i]].ofs) = var->globaldefindex_stringno[i];
				break;
			}
		}
	}
}

/// called after loading a savegame
void Cvar_UpdateAllAutoCvars(cvar_state_t *cvars)
{
	cvar_t *var;
	for (var = cvars->vars ; var ; var = var->next)
		Cvar_UpdateAutoCvar(var);
}

void Cvar_Callback(cvar_t *var)
{
	if (var == NULL)
	{
		Con_Print(CON_WARN "Cvar_Callback: var == NULL\n");
		return;
	}

	if(var->callback)
		var->callback(var);
}

/*
============
Cvar_Set
============
*/
extern cvar_t sv_disablenotify;
#ifndef XRS_RUST
static void Cvar_SetQuick_Internal (cvar_t *var, const char *value)
{
	qbool changed;
	size_t valuelen;

	changed = strcmp(var->string, value) != 0;
	// LadyHavoc: don't reallocate when there is no change
	if (!changed)
		goto cvar_callback;

	// LadyHavoc: don't reallocate when the buffer is the same size
	valuelen = strlen(value);
	if (!var->string || strlen(var->string) != valuelen)
	{
		Z_Free ((char *)var->string);	// free the old value string

		var->string = (char *)Z_Malloc (valuelen + 1);
	}
	memcpy ((char *)var->string, value, valuelen + 1);
	var->value = atof (var->string);
	var->integer = (int) var->value;
	if ((var->flags & CF_NOTIFY) && sv.active && !sv_disablenotify.integer)
		SV_BroadcastPrintf("\003^3Server cvar \"%s\" changed to \"%s\"\n", var->name, var->string);
#if 0
	// TODO: add infostring support to the server?
	if ((var->flags & CF_SERVERINFO) && changed && sv.active)
	{
		InfoString_SetValue(svs.serverinfo, sizeof(svs.serverinfo), var->name, var->string);
		if (sv.active)
		{
			MSG_WriteByte (&sv.reliable_datagram, svc_serverinfostring);
			MSG_WriteString (&sv.reliable_datagram, var->name);
			MSG_WriteString (&sv.reliable_datagram, var->string);
		}
	}
#endif
	if (var->flags & CF_USERINFO)
		CL_SetInfo(var->name, var->string, true, false, false, false);

	Cvar_UpdateAutoCvar(var);

cvar_callback:
	// Call the function stored in the cvar for bounds checking, cleanup, etc
	Cvar_Callback(var);
}
#else
void xrs_cvar_changed(cvar_t *var)
{
	if ((var->flags & CF_NOTIFY) && sv.active && !sv_disablenotify.integer)
		SV_BroadcastPrintf("\003^3Server cvar \"%s\" changed to \"%s\"\n", var->name, var->string);
	if (var->flags & CF_USERINFO)
		CL_SetInfo(var->name, var->string, true, false, false, false);
	Cvar_UpdateAutoCvar(var);
}
#endif // XRS_RUST

#ifndef XRS_RUST
void Cvar_SetQuick (cvar_t *var, const char *value)
{
	if (var == NULL)
	{
		Con_Print(CON_WARN "Cvar_SetQuick: var == NULL\n");
		return;
	}

	if (!(var->flags & CF_REGISTERED) && !(var->flags & CF_ALLOCATED))
	{
		Con_Printf(CON_WARN "Warning: Cvar_SetQuick() cannot set unregistered cvar \"%s\"\n", var->name);
		return; // setting an unregistered engine cvar crashes
	}

	if (developer_extra.integer)
		Con_DPrintf("Cvar_SetQuick({\"%s\", \"%s\", %i, \"%s\"}, \"%s\");\n", var->name, var->string, var->flags, var->defstring, value);

	Cvar_SetQuick_Internal(var, value);
}
#else
void Cvar_SetQuick (cvar_t *var, const char *value)
{
	xrs_cvar_set_quick(var, value);
}
#endif // XRS_RUST

#ifndef XRS_RUST
void Cvar_Set(cvar_state_t *cvars, const char *var_name, const char *value)
{
	cvar_t *var;
	var = Cvar_FindVar(cvars, var_name, ~0);
	if (var == NULL)
	{
		Con_Printf(CON_WARN "Cvar_Set: variable %s not found\n", var_name);
		return;
	}
	Cvar_SetQuick(var, value);
}
#else
void Cvar_Set(cvar_state_t *cvars, const char *var_name, const char *value)
{
	xrs_cvar_set(cvars, var_name, value);
}
#endif // XRS_RUST

/*
============
Cvar_SetValue
============
*/
#ifndef XRS_RUST
void Cvar_SetValueQuick(cvar_t *var, float value)
{
	char val[MAX_INPUTLINE];

	if ((float)((int)value) == value)
		dpsnprintf(val, sizeof(val), "%i", (int)value);
	else
		dpsnprintf(val, sizeof(val), "%f", value);
	Cvar_SetQuick(var, val);
}
#else
void Cvar_SetValueQuick(cvar_t *var, float value)
{
	xrs_cvar_set_value_quick(var, value);
}
#endif // XRS_RUST

#ifndef XRS_RUST
void Cvar_SetValue(cvar_state_t *cvars, const char *var_name, float value)
{
	char val[MAX_INPUTLINE];

	if ((float)((int)value) == value)
		dpsnprintf(val, sizeof(val), "%i", (int)value);
	else
		dpsnprintf(val, sizeof(val), "%f", value);
	Cvar_Set(cvars, var_name, val);
}
#else
void Cvar_SetValue(cvar_state_t *cvars, const char *var_name, float value)
{
	xrs_cvar_set_value(cvars, var_name, value);
}
#endif // XRS_RUST

void Cvar_RegisterCallback(cvar_t *variable, void (*callback)(cvar_t *))
{
	if (variable == NULL)
	{
		Con_Print(CON_WARN "Cvar_RegisterCallback: var == NULL\n");
		return;
	}

	if (!(variable->flags & cmd_local->cvars_flagsmask))
	{
		if (developer_extra.integer)
			Con_DPrintf("^6Cvar_RegisterCallback: rejecting cvar \"%s\"\n", variable->name);
		return;
	}

	variable->callback = callback;
}

void Cvar_RegisterVirtual(cvar_t *variable, const char *name )
{
	cvar_state_t *cvars = &cvars_all;
#ifndef XRS_RUST
	cvar_hash_t *hash;
	unsigned hashindex;
#endif

	if (!(variable->flags & cmd_local->cvars_flagsmask))
	{
		if (developer_extra.integer)
			Con_DPrintf("^6Cvar_RegisterVirtual: rejecting cvar \"%s\" alias \"%s\"\n", variable->name, name);
		return;
	}

#ifdef XRS_RUST
	xrs_cvar_register_virtual(cvars, cmd_local, variable, name);
#else
	if(!*name)
	{
		Con_Printf(CON_WARN "Cvar_RegisterVirtual: invalid virtual cvar name\n");
		return;
	}

	// check for overlap with a command
	if (Cmd_Exists(cmd_local, name))
	{
		Con_Printf(CON_WARN "Cvar_RegisterVirtual: %s is a command\n", name);
		return;
	}

	if(Cvar_FindVar(&cvars_all, name, 0))
	{
		Con_Printf(CON_WARN "Cvar_RegisterVirtual: %s is a cvar\n", name);
		return;
	}

	// Resize the variable->aliases list to have room for another entry and a null terminator.
	// This zero-pads when resizing, so we don't need to write the NULL terminator manually here.
	// Also if aliases is NULL this allocates fresh for the correct size, so it's fine to just do this.
	variable->aliases = (char **)Z_Realloc(variable->aliases, sizeof(char *) * (variable->aliases_size + 2));
	// Add the new alias, and increment the number of aliases in the list
	variable->aliases[variable->aliases_size++] = Z_strdup(name);

	// link to head of list in this hash table index
	hash = (cvar_hash_t *)Z_Malloc(sizeof(cvar_hash_t));
	hashindex = CRC_Block((const unsigned char *)name, strlen(name)) % CVAR_HASHSIZE;
	hash->next = cvars->hashtable[hashindex];
	cvars->hashtable[hashindex] = hash;
	hash->cvar = variable;
#endif // XRS_RUST
}

#ifndef XRS_RUST
/*
============
Cvar_Link

Links a variable to the variable list and hashtable
============
*/
static void Cvar_Link(cvar_t *variable, cvar_state_t *cvars)
{
	cvar_t *current, *next;
	cvar_hash_t *hash;
	unsigned hashindex;
	/*
	 * Link the variable in
	 * alphanumerical order
	 */
	for( current = NULL, next = cvars->vars ; next && strcmp( next->name, variable->name ) < 0 ; current = next, next = next->next )
		;
	if(current)
		current->next = variable;
	else
		cvars->vars = variable;
	variable->next = next;

	// link to head of list in this hash table index
	hash = (cvar_hash_t *)Z_Malloc(sizeof(cvar_hash_t));
	hashindex = CRC_Block((const unsigned char *)variable->name, strlen(variable->name)) % CVAR_HASHSIZE;
	hash->next = cvars->hashtable[hashindex];
	hash->cvar = variable;
	cvars->hashtable[hashindex] = hash;
}
#endif // XRS_RUST

/*
============
Cvar_RegisterVariable

Adds a freestanding variable to the variable list.
============
*/
void Cvar_RegisterVariable (cvar_t *variable)
{
	cvar_state_t *cvars = &cvars_all;
#ifndef XRS_RUST
	cvar_t *current, *cvar;
	int i;
#endif

	if (!(variable->flags & cmd_local->cvars_flagsmask))
	{
		if (developer_extra.integer)
			Con_DPrintf("^2Cvar_RegisterVariable: rejecting cvar \"%s\"\n", variable->name);
		return;
	}

	if (developer_extra.integer)
		Con_DPrintf("Cvar_RegisterVariable({\"%s\", \"%s\", %i});\n", variable->name, variable->string, variable->flags);

#ifdef XRS_RUST
	xrs_cvar_register(cvars, cmd_local, variable);
#else
	// first check to see if it has already been defined
	cvar = Cvar_FindVar(cvars, variable->name, ~0);
	if (cvar)
	{
		if (cvar->flags & CF_ALLOCATED)
		{
			if (developer_extra.integer)
				Con_DPrintf("...  replacing existing allocated cvar {\"%s\", \"%s\", %i}\n", cvar->name, cvar->string, cvar->flags);
			// fixed variables replace allocated ones
			// (because the engine directly accesses fixed variables)
			// NOTE: this isn't actually used currently
			// (all cvars are registered before config parsing)
			variable->flags &= ~CF_ALLOCATED;
			// cvar->string is now owned by variable instead
			variable->string = cvar->string;
			variable->defstring = cvar->defstring;
			variable->value = atof (variable->string);
			variable->integer = (int) variable->value;
			// Preserve autocvar status.
			memcpy(variable->globaldefindex, cvar->globaldefindex, sizeof(variable->globaldefindex));
			memcpy(variable->globaldefindex_stringno, cvar->globaldefindex_stringno, sizeof(variable->globaldefindex_stringno));
			// replace cvar with this one...
			variable->next = cvar->next;
			if (cvars->vars == cvar)
			{
				// head of the list is easy to change
				cvars->vars = variable;
			}
			else
			{
				// otherwise find it somewhere in the list
				for (current = cvars->vars;current->next != cvar;current = current->next)
					;
				current->next = variable;
			}

			// get rid of old allocated cvar
			// (but not cvar->string and cvar->defstring, because we kept those)
			Z_Free((char *)cvar->name);
			Z_Free(cvar);
		}
		else
			Con_DPrintf("Can't register variable %s, already defined\n", variable->name);
		return;
	}

	// check for overlap with a command
	if (Cmd_Exists(cmd_local, variable->name))
	{
		Con_Printf(CON_WARN "Cvar_RegisterVariable: %s is a command\n", variable->name);
		return;
	}

	// copy the value off, because future sets will Z_Free it
	variable->name = Z_strdup(variable->name);
	variable->string = Z_strdup(variable->string);
	variable->defstring = Z_strdup(variable->string);
	variable->value = atof (variable->string);
	variable->integer = (int) variable->value;
	variable->aliases = NULL;
	variable->aliases_size = 0;
	variable->initstring = NULL;

	// Mark it as not an autocvar.
	for (i = 0;i < PRVM_PROG_MAX;i++)
		variable->globaldefindex[i] = -1;

	// Safe for Cvar_SetQuick()
	variable->flags |= CF_REGISTERED;

	Cvar_Link(variable, cvars);
#endif // XRS_RUST
}

/*
============
Cvar_Get

Adds a newly allocated variable to the variable list or sets its value.
============
*/
#ifndef XRS_RUST
cvar_t *Cvar_Get(cvar_state_t *cvars, const char *name, const char *value, unsigned flags, const char *newdescription)
{
	cvar_t *cvar;
	int i;

	if (developer_extra.integer)
		Con_DPrintf("Cvar_Get(\"%s\", \"%s\", %i);\n", name, value, flags);

	// first check to see if it has already been defined
	cvar = Cvar_FindVar(cvars, name, ~0);
	if (cvar)
	{
		cvar->flags |= flags;
		Cvar_SetQuick_Internal (cvar, value);
		if(newdescription && (cvar->flags & CF_ALLOCATED))
		{
			if(cvar->description != cvar_dummy_description)
				Z_Free((char *)cvar->description);

			if(*newdescription)
				cvar->description = Z_strdup(newdescription);
			else
				cvar->description = cvar_dummy_description;
		}
		return cvar;
	}

	// check for pure evil
	if (!*name)
	{
		Con_Printf(CON_WARN "Cvar_Get: invalid variable name\n");
		return NULL;
	}

	// check for overlap with a command
	if (Cmd_Exists(cmd_local, name))
	{
		Con_Printf(CON_WARN "Cvar_Get: %s is a command\n", name);
		return NULL;
	}

	// allocate a new cvar, cvar name, and cvar string
	// TODO: factorize the following code with the one at the end of Cvar_RegisterVariable()
	// FIXME: these never get Z_Free'd
	cvar = (cvar_t *)Z_Malloc(sizeof(cvar_t));
	cvar->flags = flags | CF_ALLOCATED;
	cvar->name = Z_strdup(name);
	cvar->string = Z_strdup(value);
	cvar->defstring = Z_strdup(value);
	cvar->value = atof (cvar->string);
	cvar->integer = (int) cvar->value;
	cvar->aliases = NULL;
	cvar->aliases_size = 0;
	cvar->initstring = NULL;

	if(newdescription && *newdescription)
		cvar->description = Z_strdup(newdescription);
	else
		cvar->description = cvar_dummy_description; // actually checked by VM_cvar_type

	// Mark it as not an autocvar.
	for (i = 0;i < PRVM_PROG_MAX;i++)
		cvar->globaldefindex[i] = -1;

	Cvar_Link(cvar, cvars);

	return cvar;
}
#else
cvar_t *Cvar_Get(cvar_state_t *cvars, const char *name, const char *value, unsigned flags, const char *newdescription)
{
	return xrs_cvar_get(cvars, cmd_local, name, value, flags, newdescription);
}
#endif // XRS_RUST

/// For "quiet" mode pass NULL as the callername.
/// Returns true if the cvar was deleted.
#ifndef XRS_RUST
static qbool Cvar_Delete(cvar_state_t *cvars, const char *name, const char *callername)
{
	cvar_t *cvar, *prev;
	cvar_hash_t **hashlinkptr, *oldhashlink;
	const char *progname;

	hashlinkptr = Cvar_FindVarLink(cvars, name, &prev, ~0);
	if(!hashlinkptr)
	{
		if (callername)
			Con_Printf("%s: cvar \"%s\" is not defined.\n", callername, name);
		return false;
	}
	cvar = (*hashlinkptr)->cvar;

	if(!(cvar->flags & CF_ALLOCATED))
	{
		if (callername)
			Con_Printf(CON_WARN "%s: engine cvar \"%s\" cannot be deleted!\n", callername, cvar->name);
		return false;
	}
	if ((progname = Cvar_IsAutoCvar(cvar)))
	{
		if (callername)
			Con_Printf(CON_WARN "%s: unable to delete cvar \"%s\", it is an autocvar used by running %s progs!\n", callername, cvar->name, progname);
		return false;
	}

	if(cvar == cvars->vars)
		cvars->vars = cvar->next;
	else
		prev->next = cvar->next;

	if(cvar->description != cvar_dummy_description)
		Z_Free((char *)cvar->description);
	Z_Free((char *)cvar->name);
	Z_Free((char *)cvar->string);
	Z_Free((char *)cvar->defstring);
	Z_Free(cvar);

	oldhashlink = *hashlinkptr;
	*hashlinkptr = (*hashlinkptr)->next;
	Z_Free(oldhashlink);

	return true;
}
#endif // XRS_RUST

#ifndef XRS_RUST
qbool Cvar_Readonly (cvar_t *var, const char *cmd_name)
{
	if (var->flags & CF_READONLY)
	{
		Con_Print(CON_WARN);
		if(cmd_name)
			Con_Printf("%s: ",cmd_name);
		Con_Printf("%s is read-only\n", var->name);
		return true;
	}
	return false;
}
#else
qbool Cvar_Readonly (cvar_t *var, const char *cmd_name)
{
	return xrs_cvar_readonly(var, cmd_name);
}
#endif // XRS_RUST

/*
============
Cvar_Command

Handles variable inspection and changing from the console
============
*/
#ifndef XRS_RUST
qbool	Cvar_Command (cmd_state_t *cmd)
{
	cvar_state_t	*cvars = cmd->cvars;
	cvar_t			*v;

	// check variables
	v = Cvar_FindVar(cvars, Cmd_Argv(cmd, 0), (cmd->cvars_flagsmask));
	if (!v)
		return false;

	// perform a variable print or set
	if (Cmd_Argc(cmd) == 1)
	{
		Cvar_PrintHelp(v, Cmd_Argv(cmd, 0), true);
		return true;
	}

	if (developer_extra.integer)
		Con_DPrint("Cvar_Command: ");

	if(Cvar_Readonly(v, NULL))
		return true;

	Cvar_SetQuick(v, Cmd_Argv(cmd, 1));
	if (developer_extra.integer)
		Con_DPrint("\n");
	return true;
}
#else
qbool	Cvar_Command (cmd_state_t *cmd)
{
	return xrs_cvar_command(cmd);
}
#endif // XRS_RUST

#ifndef XRS_RUST
void Cvar_UnlockDefaults(cmd_state_t *cmd)
{
	cvar_state_t *cvars = cmd->cvars;
	cvar_t *var;
	// unlock the default values of all cvars
	for (var = cvars->vars ; var ; var = var->next)
		var->flags &= ~CF_DEFAULTSET;
}
#else
void Cvar_UnlockDefaults(cmd_state_t *cmd)
{
	xrs_cvar_unlock_defaults(cmd->cvars);
}
#endif // XRS_RUST

#ifndef XRS_RUST
void Cvar_LockDefaults_f(cmd_state_t *cmd)
{
	cvar_state_t *cvars = cmd->cvars;
	cvar_t *var;
	// lock in the default values of all cvars
	for (var = cvars->vars ; var ; var = var->next)
	{
		if (!(var->flags & CF_DEFAULTSET))
		{
			size_t alloclen;

			//Con_Printf("locking cvar %s (%s -> %s)\n", var->name, var->string, var->defstring);
			var->flags |= CF_DEFAULTSET;
			Z_Free((char *)var->defstring);
			alloclen = strlen(var->string) + 1;
			var->defstring = (char *)Z_Malloc(alloclen);
			memcpy((char *)var->defstring, var->string, alloclen);
		}
	}
}
#else
void Cvar_LockDefaults_f(cmd_state_t *cmd)
{
	xrs_cvar_lock_defaults(cmd->cvars);
}
#endif // XRS_RUST

#ifndef XRS_RUST
void Cvar_SaveInitState(cvar_state_t *cvars)
{
	cvar_t *c;

	for (c = cvars->vars;c;c = c->next)
		if ((c->flags & (CF_PERSISTENT | CF_READONLY)) == 0)
			c->initstring = Z_strdup(c->string);
}
#else
void Cvar_SaveInitState(cvar_state_t *cvars)
{
	xrs_cvar_save_init_state(cvars);
}
#endif // XRS_RUST

#ifndef XRS_RUST
void Cvar_RestoreInitState(cvar_state_t *cvars)
{
	cvar_t *c, *cp;

	for (cp = cvars->vars; (c = cp);)
	{
		cp = c->next; // get next cvar now in case we delete this cvar

		if (c->initstring)
		{
			// restore this cvar, it existed at init
			Con_DPrintf("Cvar_RestoreInitState: Restoring cvar \"%s\"\n", c->name);

			/* bones_was_here: intentionally NOT restoring defstring in this function.
			 * The only callsite, Host_LoadConfig_f, will re-exec quake.rc, default.cfg, etc.
			 * Defaults are unlocked here, so Cvar_LockDefaults_f will reset the defstring.
			 * This is more correct than restoring the defstring here
			 * because a gamedir change could load configs that should change defaults.
			 */

			Cvar_SetQuick(c, c->initstring);
			c->flags &= ~CF_DEFAULTSET;
		}
		else if (!(c->flags & (CF_PERSISTENT | CF_READONLY))) // cvars with those flags have no initstring AND may not be deleted or reset
		{
			// remove this cvar, it did not exist at init
			Con_DPrintf("Cvar_RestoreInitState: cvar \"%s\"", c->name);
			if (Cvar_Delete(cvars, c->name, NULL))
				Con_DPrint("deleted.\n");
			else
			{
				// In this case, at least reset it to the default.
				Con_DPrint("reset.\n");
				Cvar_SetQuick(c, c->defstring);
			}
		}
	}
}
#else
void Cvar_RestoreInitState(cvar_state_t *cvars)
{
	xrs_cvar_restore_init_state(cvars);
}
#endif // XRS_RUST

#ifndef XRS_RUST
void Cvar_ResetToDefaults_All_f(cmd_state_t *cmd)
{
	cvar_state_t *cvars = cmd->cvars;
	cvar_t *var;
	// restore the default values of all cvars
	for (var = cvars->vars ; var ; var = var->next)
	{
		if((var->flags & (CF_PERSISTENT | CF_READONLY)) == 0)
			Cvar_SetQuick(var, var->defstring);
	}
}
#else
void Cvar_ResetToDefaults_All_f(cmd_state_t *cmd)
{
	xrs_cvar_reset_to_defaults(cmd->cvars, 0);
}
#endif // XRS_RUST

#ifndef XRS_RUST
void Cvar_ResetToDefaults_NoSaveOnly_f(cmd_state_t *cmd)
{
	cvar_state_t *cvars = cmd->cvars;
	cvar_t *var;
	// restore the default values of all cvars
	for (var = cvars->vars ; var ; var = var->next)
	{
		if ((var->flags & (CF_PERSISTENT | CF_READONLY | CF_ARCHIVE)) == 0)
			Cvar_SetQuick(var, var->defstring);
	}
}
#else
void Cvar_ResetToDefaults_NoSaveOnly_f(cmd_state_t *cmd)
{
	xrs_cvar_reset_to_defaults(cmd->cvars, 1);
}
#endif // XRS_RUST


#ifndef XRS_RUST
void Cvar_ResetToDefaults_SaveOnly_f(cmd_state_t *cmd)
{
	cvar_state_t *cvars = cmd->cvars;
	cvar_t *var;
	// restore the default values of all cvars
	for (var = cvars->vars ; var ; var = var->next)
	{
		if ((var->flags & (CF_PERSISTENT | CF_READONLY | CF_ARCHIVE)) == CF_ARCHIVE)
			Cvar_SetQuick(var, var->defstring);
	}
}
#else
void Cvar_ResetToDefaults_SaveOnly_f(cmd_state_t *cmd)
{
	xrs_cvar_reset_to_defaults(cmd->cvars, 2);
}
#endif // XRS_RUST

/*
============
Cvar_WriteVariables

Writes lines containing "set variable value" for all variables
with the archive flag set to true.
============
*/
#ifndef XRS_RUST
void Cvar_WriteVariables (cvar_state_t *cvars, qfile_t *f)
{
	cvar_t	*var;
	char buf1[MAX_INPUTLINE], buf2[MAX_INPUTLINE];

	// don't save cvars that match their default value
	for (var = cvars->vars ; var ; var = var->next) {
		if ((var->flags & CF_ARCHIVE) && (strcmp(var->string, var->defstring) || ((var->flags & CF_ALLOCATED) && !(var->flags & CF_DEFAULTSET))))
		{
			Cmd_QuoteString(buf1, sizeof(buf1), var->name, "\"\\$", false);
			Cmd_QuoteString(buf2, sizeof(buf2), var->string, "\"\\$", false);
			FS_Printf(f, "%s\"%s\" \"%s\"\n", var->flags & CF_ALLOCATED ? "seta " : "", buf1, buf2);
		}
	}
}
#else
void Cvar_WriteVariables (cvar_state_t *cvars, qfile_t *f)
{
	xrs_cvar_write_variables(cvars, f);
}
#endif // XRS_RUST

// Added by EvilTypeGuy eviltypeguy@qeradiant.com
// 2000-01-09 CvarList command By Matthias "Maddes" Buecher, http://www.inside3d.com/qip/
/*
=========
Cvar_List
=========
*/
#ifndef XRS_RUST
void Cvar_List_f(cmd_state_t *cmd)
{
	cvar_state_t *cvars = cmd->cvars;
	cvar_t *cvar;
	const char *partial;
	int count;
	qbool ispattern;
	char vabuf[1024];

	if (Cmd_Argc(cmd) > 1)
	{
		partial = Cmd_Argv(cmd, 1);
		ispattern = (strchr(partial, '*') || strchr(partial, '?'));
		if(!ispattern)
			partial = va(vabuf, sizeof(vabuf), "%s*", partial);
	}
	else
	{
		partial = va(vabuf, sizeof(vabuf), "*");
		ispattern = false;
	}

	count = 0;
	for (cvar = cvars->vars; cvar; cvar = cvar->next)
	{
		if (matchpattern_with_separator(cvar->name, partial, false, "", false))
		{
			Cvar_PrintHelp(cvar, cvar->name, true);
			count++;
		}
		for (char **alias = cvar->aliases; alias && *alias; alias++)
		{
			if (matchpattern_with_separator(*alias, partial, false, "", false))
			{
				Cvar_PrintHelp(cvar, *alias, true);
				count++;
			}
		}
	}

	if (Cmd_Argc(cmd) > 1)
	{
		if(ispattern)
			Con_Printf("%i cvar%s matching \"%s\"\n", count, (count > 1) ? "s" : "", partial);
		else
			Con_Printf("%i cvar%s beginning with \"%s\"\n", count, (count > 1) ? "s" : "", Cmd_Argv(cmd,1));
	}
	else
		Con_Printf("%i cvar(s)\n", count);
}
#else
void Cvar_List_f(cmd_state_t *cmd)
{
	xrs_cvar_list(cmd);
}
#endif // XRS_RUST
// 2000-01-09 CvarList command by Maddes

#ifndef XRS_RUST
void Cvar_Set_f(cmd_state_t *cmd)
{
	cvar_state_t *cvars = cmd->cvars;
	cvar_t *cvar;

	// make sure it's the right number of parameters
	if (Cmd_Argc(cmd) < 3)
	{
		Con_Printf("Set: wrong number of parameters, usage: set <variablename> <value> [<description>]\n");
		return;
	}

	// check if it's read-only
	cvar = Cvar_FindVar(cvars, Cmd_Argv(cmd, 1), ~0);
	if (cvar)
		if(Cvar_Readonly(cvar,"Set"))
			return;

	if (developer_extra.integer)
		Con_DPrint("Set: ");

	// all looks ok, create/modify the cvar
	Cvar_Get(cvars, Cmd_Argv(cmd, 1), Cmd_Argv(cmd, 2), cmd->cvars_flagsmask, Cmd_Argc(cmd) > 3 ? Cmd_Argv(cmd, 3) : NULL);
}
#else
void Cvar_Set_f(cmd_state_t *cmd)
{
	xrs_cvar_set_f(cmd, cmd_local, false);
}
#endif // XRS_RUST

#ifndef XRS_RUST
void Cvar_SetA_f(cmd_state_t *cmd)
{
	cvar_state_t *cvars = cmd->cvars;
	cvar_t *cvar;

	// make sure it's the right number of parameters
	if (Cmd_Argc(cmd) < 3)
	{
		Con_Printf("SetA: wrong number of parameters, usage: seta <variablename> <value> [<description>]\n");
		return;
	}

	// check if it's read-only
	cvar = Cvar_FindVar(cvars, Cmd_Argv(cmd, 1), ~0);
	if (cvar)
		if(Cvar_Readonly(cvar,"SetA"))
			return;

	if (developer_extra.integer)
		Con_DPrint("SetA: ");

	// all looks ok, create/modify the cvar
	Cvar_Get(cvars, Cmd_Argv(cmd, 1), Cmd_Argv(cmd, 2), cmd->cvars_flagsmask | CF_ARCHIVE, Cmd_Argc(cmd) > 3 ? Cmd_Argv(cmd, 3) : NULL);
}
#else
void Cvar_SetA_f(cmd_state_t *cmd)
{
	xrs_cvar_set_f(cmd, cmd_local, true);
}
#endif // XRS_RUST

#ifndef XRS_RUST
void Cvar_Del_f(cmd_state_t *cmd)
{
	cvar_state_t *cvars = cmd->cvars;
	int i;

	if(Cmd_Argc(cmd) < 2)
	{
		Con_Printf("%s: wrong number of parameters, usage: unset <variablename1> [<variablename2> ...]\n", Cmd_Argv(cmd, 0));
		return;
	}
	for(i = 1; i < Cmd_Argc(cmd); ++i)
		Cvar_Delete(cvars, Cmd_Argv(cmd, i), Cmd_Argv(cmd, 0));
}
#else
void Cvar_Del_f(cmd_state_t *cmd)
{
	xrs_cvar_del_f(cmd);
}
#endif // XRS_RUST

#ifdef FILLALLCVARSWITHRUBBISH
void Cvar_FillAll_f(cmd_state_t *cmd)
{
	char *buf, *p, *q;
	int n, i;
	cvar_t *var;
	qbool verify;
	if(Cmd_Argc(cmd) != 2)
	{
		Con_Printf("Usage: %s length to plant rubbish\n", Cmd_Argv(cmd, 0));
		Con_Printf("Usage: %s -length to verify that the rubbish is still there\n", Cmd_Argv(cmd, 0));
		return;
	}
	n = atoi(Cmd_Argv(cmd, 1));
	verify = (n < 0);
	if(verify)
		n = -n;
	buf = Z_Malloc(n + 1);
	buf[n] = 0;
	for(var = cvars->vars; var; var = var->next)
	{
		for(i = 0, p = buf, q = var->name; i < n; ++i)
		{
			*p++ = *q++;
			if(!*q)
				q = var->name;
		}
		if(verify && strcmp(var->string, buf))
		{
			Con_Printf("\n%s does not contain the right rubbish, either this is the first run or a possible overrun was detected, or something changed it intentionally; it DOES contain: %s\n", var->name, var->string);
		}
		Cvar_SetQuick(var, buf);
	}
	Z_Free(buf);
}
#endif /* FILLALLCVARSWITHRUBBISH */

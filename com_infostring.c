/*
Copyright (C) 2006-2021 DarkPlaces contributors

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

#include "darkplaces.h"

#ifdef XRS_RUST
// xonotic-rs: under XRS_RUST the bodies are Rust (crates/xrs/src/vmstr/infostring.rs), which prints through these two
size_t xrs_infostring_getvalue(const char *buffer, const char *key, char *value, size_t valuesize);
void xrs_infostring_setvalue(char *buffer, size_t bufferlength, const char *key, const char *value);
void xrs_infostring_printall(const char *buffer);
void xrs_infostring_error(int code, const char *key, const char *value);
void xrs_infostring_print(const char *key, int keylen, const char *value, int valuelen);

void xrs_infostring_error(int code, const char *key, const char *value)
{
	switch (code)
	{
	case 0: Con_Printf("InfoString_GetValue: no room in value\n"); break;
	case 1: Con_Printf("InfoString_GetValue: key name \"%s\" contains \\ which is not possible in an infostring\n", key); break;
	case 2: Con_Printf("InfoString_SetValue: key name \"%s\" contains \" which is not allowed in an infostring\n", key); break;
	case 3: Con_Printf("InfoString_GetValue: can not look up a key with no name\n"); break;
	case 4: Con_Printf("InfoString_SetValue: \"%s\" \"%s\" contains \\ which is not possible to store in an infostring\n", key, value); break;
	case 5: Con_Printf("InfoString_SetValue: \"%s\" \"%s\" contains \" which is not allowed in an infostring\n", key, value); break;
	case 6: Con_Printf("InfoString_SetValue: can not set a key with no name\n"); break;
	case 7: Con_Printf("InfoString_SetValue: no room for \"%s\" \"%s\" in infostring\n", key, value); break;
	}
}

void xrs_infostring_print(const char *key, int keylen, const char *value, int valuelen)
{
	if (!value)
		Con_Printf("InfoString_Print: corrupt string\n");
	else if (!valuelen)
		Con_Printf("%20.*s %s\n", keylen, key, "NO VALUE"); // empty value is an error case
	else
		Con_Printf("%20.*s %.*s\n", keylen, key, valuelen, value);
}
#endif

size_t InfoString_GetValue(const char *buffer, const char *key, char *value, size_t valuesize)
{
#ifndef XRS_RUST
	unsigned pos = 0, j;
	size_t keylength;

	if (!key)
		key = "";
	keylength = strlen(key);
	if (valuesize < 1 || !value)
	{
		Con_Printf("InfoString_GetValue: no room in value\n");
		return 0;
	}
	value[0] = '\0';
	if (strchr(key, '\\'))
	{
		Con_Printf("InfoString_GetValue: key name \"%s\" contains \\ which is not possible in an infostring\n", key);
		return 0;
	}
	if (strchr(key, '\"'))
	{
		Con_Printf("InfoString_SetValue: key name \"%s\" contains \" which is not allowed in an infostring\n", key);
		return 0;
	}
	if (!key[0])
	{
		Con_Printf("InfoString_GetValue: can not look up a key with no name\n");
		return 0;
	}
	while (buffer[pos] == '\\')
	{
		if (!memcmp(buffer + pos+1, key, keylength) &&
				(buffer[pos+1 + keylength] == 0 ||
				 buffer[pos+1 + keylength] == '\\'))
		{
			pos += 1 + keylength;           // Skip \key
			if (buffer[pos] == '\\') pos++; // Skip \ before value.
			for (j = 0;buffer[pos+j] && buffer[pos+j] != '\\' && j < valuesize - 1;j++)
				value[j] = buffer[pos+j];
			value[j] = '\0';
			return j;
		}
		if (buffer[pos] == '\\') pos++; // Skip \ before value.
		for (pos++;buffer[pos] && buffer[pos] != '\\';pos++);
		if (buffer[pos] == '\\') pos++; // Skip \ before value.
		for (pos++;buffer[pos] && buffer[pos] != '\\';pos++);
	}
	// if we reach this point the key was not found
	return 0;
#else
	return xrs_infostring_getvalue(buffer, key, value, valuesize);
#endif
}

void InfoString_SetValue(char *buffer, size_t bufferlength, const char *key, const char *value)
{
#ifndef XRS_RUST
	int pos = 0, pos2;
	size_t keylength;
	if (!key)
		key = "";
	if (!value)
		value = "";
	keylength = strlen(key);
	if (strchr(key, '\\') || strchr(value, '\\'))
	{
		Con_Printf("InfoString_SetValue: \"%s\" \"%s\" contains \\ which is not possible to store in an infostring\n", key, value);
		return;
	}
	if (strchr(key, '\"') || strchr(value, '\"'))
	{
		Con_Printf("InfoString_SetValue: \"%s\" \"%s\" contains \" which is not allowed in an infostring\n", key, value);
		return;
	}
	if (!key[0])
	{
		Con_Printf("InfoString_SetValue: can not set a key with no name\n");
		return;
	}
	while (buffer[pos] == '\\')
	{
		if (!memcmp(buffer + pos+1, key, keylength) &&
				(buffer[pos+1 + keylength] == 0 ||
				 buffer[pos+1 + keylength] == '\\'))
			break;
		if (buffer[pos] == '\\') pos++; // Skip \ before value.
		for (;buffer[pos] && buffer[pos] != '\\';pos++);
		if (buffer[pos] == '\\') pos++; // Skip \ before value.
		for (;buffer[pos] && buffer[pos] != '\\';pos++);
	}
	// if we found the key, find the end of it because we will be replacing it
	pos2 = pos;
	if (buffer[pos] == '\\')
	{
		pos2 += 1 + (int)keylength;  // Skip \key
		if (buffer[pos2] == '\\') pos2++; // Skip \ before value.
		for (;buffer[pos2] && buffer[pos2] != '\\';pos2++);
	}
	if (bufferlength <= pos + 1 + strlen(key) + 1 + strlen(value) + strlen(buffer + pos2))
	{
		Con_Printf("InfoString_SetValue: no room for \"%s\" \"%s\" in infostring\n", key, value);
		return;
	}
	if (value[0])
	{
		// set the key/value and append the remaining text
		char tempbuffer[MAX_INPUTLINE];
		dp_strlcpy(tempbuffer, buffer + pos2, sizeof(tempbuffer));
		dpsnprintf(buffer + pos, bufferlength - pos, "\\%s\\%s%s", key, value, tempbuffer);
	}
	else
	{
		// just remove the key from the text
		dp_strlcpy(buffer + pos, buffer + pos2, bufferlength - pos);
	}
#else
	xrs_infostring_setvalue(buffer, bufferlength, key, value);
#endif
}

void InfoString_Print(char *buffer)
{
#ifndef XRS_RUST
	int i;
	char key[MAX_INPUTLINE];
	char value[MAX_INPUTLINE];
	while (*buffer)
	{
		if (*buffer != '\\')
		{
			Con_Printf("InfoString_Print: corrupt string\n");
			return;
		}
		for (buffer++, i = 0;*buffer && *buffer != '\\';buffer++)
			if (i < (int)sizeof(key)-1)
				key[i++] = *buffer;
		key[i] = 0;
		if (*buffer != '\\')
		{
			Con_Printf("InfoString_Print: corrupt string\n");
			return;
		}
		for (buffer++, i = 0;*buffer && *buffer != '\\';buffer++)
			if (i < (int)sizeof(value)-1)
				value[i++] = *buffer;
		value[i] = 0;
		// empty value is an error case
		Con_Printf("%20s %s\n", key, value[0] ? value : "NO VALUE");
	}
#else
	xrs_infostring_printall(buffer);
#endif
}

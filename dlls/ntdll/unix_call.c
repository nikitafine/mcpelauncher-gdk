/*
 * Exported Unix-call wrapper for PE Unix libraries.
 *
 * Copyright 2026 Nikita Fine
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 */

#include <stdarg.h>

#include "ntstatus.h"
#define WIN32_NO_STATUS
#include "windef.h"
#include "winternl.h"

extern NTSTATUS (WINAPI *__wine_unix_call_dispatcher)( UINT64 handle, unsigned int code, void *args );

NTSTATUS WINAPI __wine_unix_call( UINT64 handle, unsigned int code, void *args )
{
    return __wine_unix_call_dispatcher( handle, code, args );
}

/*
 * Xbox Game runtime Library
 *  GDK Component: Game protocol and invite API stubs
 *
 * Written by Weather
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301, USA
 */

#ifndef __WINE_GDKC_XGAMEEVENTS_H
#define __WINE_GDKC_XGAMEEVENTS_H

#include <windows.h>
#include <unknwn.h>
#include <xtaskqueue.h>

typedef struct IXGameProtocolImpl IXGameProtocolImpl;
typedef struct IXGameInviteImpl IXGameInviteImpl;

typedef void CALLBACK XGameProtocolActivationCallback( void *context, const char *uri );
typedef void CALLBACK XGameInviteEventCallback( void *context, const char *invite_uri );

typedef struct IXGameProtocolImplVtbl
{
    HRESULT (STDMETHODCALLTYPE *QueryInterface)( IXGameProtocolImpl *This, REFIID riid, void **out );
    ULONG   (STDMETHODCALLTYPE *AddRef)( IXGameProtocolImpl *This );
    ULONG   (STDMETHODCALLTYPE *Release)( IXGameProtocolImpl *This );

    HRESULT (STDMETHODCALLTYPE *RegisterForActivation)( IXGameProtocolImpl *This, XTaskQueueHandle queue,
            void *context, XGameProtocolActivationCallback *callback, XTaskQueueRegistrationToken *token );
    BOOLEAN (STDMETHODCALLTYPE *UnregisterForActivation)( IXGameProtocolImpl *This,
            XTaskQueueRegistrationToken token, BOOLEAN wait );
} IXGameProtocolImplVtbl;

struct IXGameProtocolImpl
{
    const IXGameProtocolImplVtbl *lpVtbl;
};

typedef struct IXGameInviteImplVtbl
{
    HRESULT (STDMETHODCALLTYPE *QueryInterface)( IXGameInviteImpl *This, REFIID riid, void **out );
    ULONG   (STDMETHODCALLTYPE *AddRef)( IXGameInviteImpl *This );
    ULONG   (STDMETHODCALLTYPE *Release)( IXGameInviteImpl *This );

    HRESULT (STDMETHODCALLTYPE *RegisterForEvent)( IXGameInviteImpl *This, XTaskQueueHandle queue,
            void *context, XGameInviteEventCallback *callback, XTaskQueueRegistrationToken *token );
    BOOLEAN (STDMETHODCALLTYPE *UnregisterForEvent)( IXGameInviteImpl *This,
            XTaskQueueRegistrationToken token, BOOLEAN wait );
} IXGameInviteImplVtbl;

struct IXGameInviteImpl
{
    const IXGameInviteImplVtbl *lpVtbl;
};

struct x_game_protocol
{
    IXGameProtocolImpl IXGameProtocolImpl_iface;
    LONG ref;
};

struct x_game_invite
{
    IXGameInviteImpl IXGameInviteImpl_iface;
    LONG ref;
};

extern IXGameProtocolImpl *x_game_protocol_impl;
extern IXGameInviteImpl *x_game_invite_impl;

DEFINE_GUID(CLSID_XGameProtocolImpl, 0x95fd18d2, 0x74dd, 0x4d7c, 0xaa,0x1b, 0x0b,0x51,0x82,0x76,0x65,0xd6);
DEFINE_GUID(IID_IXGameProtocolImpl, 0x026b010c, 0x06c3, 0x4cdd, 0xbb,0xcb, 0x43,0xf2,0x29,0xdb,0x1c,0xff);

DEFINE_GUID(CLSID_XGameInviteImpl, 0x0651aae2, 0x4012, 0x4077, 0xbf,0x84, 0x8b,0x90,0x97,0x09,0x0e,0x2c);
DEFINE_GUID(IID_IXGameInviteImpl, 0x0651aae2, 0x4012, 0x4077, 0xbf,0x84, 0x8b,0x90,0x97,0x09,0x0e,0x2c);

#endif

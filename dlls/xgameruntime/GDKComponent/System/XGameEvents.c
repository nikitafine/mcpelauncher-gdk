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

#include "XGameEvents.h"

#include "wine/debug.h"

WINE_DEFAULT_DEBUG_CHANNEL(gdkc);

static LONG next_registration_token = 1;

static void init_registration_token( XTaskQueueRegistrationToken *token )
{
    if ( token ) token->token = InterlockedIncrement( &next_registration_token );
}

static inline struct x_game_protocol *impl_from_IXGameProtocolImpl( IXGameProtocolImpl *iface )
{
    return CONTAINING_RECORD( iface, struct x_game_protocol, IXGameProtocolImpl_iface );
}

static HRESULT WINAPI x_game_protocol_QueryInterface( IXGameProtocolImpl *iface, REFIID iid, void **out )
{
    struct x_game_protocol *impl = impl_from_IXGameProtocolImpl( iface );

    TRACE( "iface %p, iid %s, out %p.\n", iface, debugstr_guid( iid ), out );

    if (IsEqualGUID( iid, &IID_IUnknown ) ||
        IsEqualGUID( iid, &IID_IXGameProtocolImpl ))
    {
        *out = &impl->IXGameProtocolImpl_iface;
        impl->IXGameProtocolImpl_iface.lpVtbl->AddRef( *out );
        return S_OK;
    }

    FIXME( "%s not implemented, returning E_NOINTERFACE.\n", debugstr_guid( iid ) );
    *out = NULL;
    return E_NOINTERFACE;
}

static ULONG WINAPI x_game_protocol_AddRef( IXGameProtocolImpl *iface )
{
    struct x_game_protocol *impl = impl_from_IXGameProtocolImpl( iface );
    ULONG ref = InterlockedIncrement( &impl->ref );
    TRACE( "iface %p increasing refcount to %lu.\n", iface, ref );
    return ref;
}

static ULONG WINAPI x_game_protocol_Release( IXGameProtocolImpl *iface )
{
    struct x_game_protocol *impl = impl_from_IXGameProtocolImpl( iface );
    ULONG ref = InterlockedDecrement( &impl->ref );
    TRACE( "iface %p decreasing refcount to %lu.\n", iface, ref );
    return ref;
}

static HRESULT WINAPI x_game_protocol_RegisterForActivation( IXGameProtocolImpl *iface, XTaskQueueHandle queue,
        void *context, XGameProtocolActivationCallback *callback, XTaskQueueRegistrationToken *token )
{
    FIXME( "iface %p, queue %p, context %p, callback %p, token %p semi-stub.\n",
            iface, queue, context, callback, token );

    if ( !token ) return E_POINTER;

    init_registration_token( token );
    return S_OK;
}

static BOOLEAN WINAPI x_game_protocol_UnregisterForActivation( IXGameProtocolImpl *iface,
        XTaskQueueRegistrationToken token, BOOLEAN wait )
{
    FIXME( "iface %p, token %s, wait %d semi-stub.\n", iface, wine_dbgstr_longlong( token.token ), wait );
    return TRUE;
}

static const struct IXGameProtocolImplVtbl x_game_protocol_vtbl =
{
    x_game_protocol_QueryInterface,
    x_game_protocol_AddRef,
    x_game_protocol_Release,
    x_game_protocol_RegisterForActivation,
    x_game_protocol_UnregisterForActivation
};

static struct x_game_protocol x_game_protocol =
{
    {&x_game_protocol_vtbl},
    0,
};

IXGameProtocolImpl *x_game_protocol_impl = &x_game_protocol.IXGameProtocolImpl_iface;

static inline struct x_game_invite *impl_from_IXGameInviteImpl( IXGameInviteImpl *iface )
{
    return CONTAINING_RECORD( iface, struct x_game_invite, IXGameInviteImpl_iface );
}

static HRESULT WINAPI x_game_invite_QueryInterface( IXGameInviteImpl *iface, REFIID iid, void **out )
{
    struct x_game_invite *impl = impl_from_IXGameInviteImpl( iface );

    TRACE( "iface %p, iid %s, out %p.\n", iface, debugstr_guid( iid ), out );

    if (IsEqualGUID( iid, &IID_IUnknown ) ||
        IsEqualGUID( iid, &IID_IXGameInviteImpl ))
    {
        *out = &impl->IXGameInviteImpl_iface;
        impl->IXGameInviteImpl_iface.lpVtbl->AddRef( *out );
        return S_OK;
    }

    FIXME( "%s not implemented, returning E_NOINTERFACE.\n", debugstr_guid( iid ) );
    *out = NULL;
    return E_NOINTERFACE;
}

static ULONG WINAPI x_game_invite_AddRef( IXGameInviteImpl *iface )
{
    struct x_game_invite *impl = impl_from_IXGameInviteImpl( iface );
    ULONG ref = InterlockedIncrement( &impl->ref );
    TRACE( "iface %p increasing refcount to %lu.\n", iface, ref );
    return ref;
}

static ULONG WINAPI x_game_invite_Release( IXGameInviteImpl *iface )
{
    struct x_game_invite *impl = impl_from_IXGameInviteImpl( iface );
    ULONG ref = InterlockedDecrement( &impl->ref );
    TRACE( "iface %p decreasing refcount to %lu.\n", iface, ref );
    return ref;
}

static HRESULT WINAPI x_game_invite_RegisterForEvent( IXGameInviteImpl *iface, XTaskQueueHandle queue,
        void *context, XGameInviteEventCallback *callback, XTaskQueueRegistrationToken *token )
{
    FIXME( "iface %p, queue %p, context %p, callback %p, token %p semi-stub.\n",
            iface, queue, context, callback, token );

    if ( !token ) return E_POINTER;

    init_registration_token( token );
    return S_OK;
}

static BOOLEAN WINAPI x_game_invite_UnregisterForEvent( IXGameInviteImpl *iface,
        XTaskQueueRegistrationToken token, BOOLEAN wait )
{
    FIXME( "iface %p, token %s, wait %d semi-stub.\n", iface, wine_dbgstr_longlong( token.token ), wait );
    return TRUE;
}

static const struct IXGameInviteImplVtbl x_game_invite_vtbl =
{
    x_game_invite_QueryInterface,
    x_game_invite_AddRef,
    x_game_invite_Release,
    x_game_invite_RegisterForEvent,
    x_game_invite_UnregisterForEvent
};

static struct x_game_invite x_game_invite =
{
    {&x_game_invite_vtbl},
    0,
};

IXGameInviteImpl *x_game_invite_impl = &x_game_invite.IXGameInviteImpl_iface;

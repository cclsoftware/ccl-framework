//************************************************************************************************
//
// This file is part of Crystal Class Library (R)
// Copyright (c) 2026 CCL Software Licensing GmbH.
// All Rights Reserved.
//
// Licensed for use under either:
//  1. a Commercial License provided by CCL Software Licensing GmbH, or
//  2. GNU Affero General Public License v3.0 (AGPLv3).
// 
// You must choose and comply with one of the above licensing options.
// For more information, please visit ccl.dev.
//
// Filename    : core/platform/linux/coresocket.linux.h
// Description : Linux Socket Functions
//
//************************************************************************************************

#ifndef _coresocket_linux_h
#define _coresocket_linux_h

#include "core/platform/shared/posix/coresocket.posix.h"

#include <netinet/tcp.h>

namespace Core {
namespace Platform {

//************************************************************************************************
// LinuxSocket
/** Also used as base class on Android. */
//************************************************************************************************

class LinuxSocket: public PosixSocket
{
public:
	LinuxSocket (SocketID socket);
	LinuxSocket (Sockets::AddressFamily addressFamily, Sockets::SocketType type, Sockets::ProtocolType protocol);

	// PosixSocket
	int checkState (CheckHint hint, int timeout) const override;
};

#if CORE_PLATFORM_LINUX
typedef LinuxSocket Socket;
#endif

//************************************************************************************************
// SocketIDSet
//************************************************************************************************

typedef PosixSocketIDSet SocketIDSet;

} // namespace Platform
} // namespace Core

#endif // _coresocket_linux_h

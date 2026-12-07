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
// Filename    : core/platform/linux/coresocket.linux.cpp
// Description : Linux Socket Functions
//
//************************************************************************************************

#include "core/platform/linux/coresocket.linux.h"

#include <poll.h>

namespace Core {
namespace Platform {

//************************************************************************************************
// SocketSets
//************************************************************************************************

namespace SocketSets
{
	fd_set* toFdSet (ISocketIDSet* set)
	{
		return set ? static_cast<SocketIDSet*> (set)->getSet () : nullptr;
	}

	int select (SocketID highestSocket, ISocketIDSet* readList, ISocketIDSet* writeList, ISocketIDSet* errorList, int timeout_ms)
	{
		return PosixSocketSets::select (highestSocket, toFdSet (readList), toFdSet (writeList), toFdSet (errorList), timeout_ms);
	}
}

} // namespace Platform
} // namespace Core

using namespace Core;
using namespace Sockets;
using namespace Platform;

//************************************************************************************************
// LinuxSocket
//************************************************************************************************

LinuxSocket::LinuxSocket (SocketID socket)
: PosixSocket (socket)
{}

//////////////////////////////////////////////////////////////////////////////////////////////////

LinuxSocket::LinuxSocket (AddressFamily addressFamily, SocketType type, ProtocolType protocol)
: PosixSocket (addressFamily, type, protocol)
{}

//////////////////////////////////////////////////////////////////////////////////////////////////

int LinuxSocket::checkState (CheckHint hint, int timeout) const
{
	// use poll() instead of select(): an fd_set can only hold descriptors below FD_SETSIZE (1024),
	// but a process with many open files gets socket descriptors above that limit
	pollfd entry = {};
	entry.fd = static_cast<int> (socket);
	switch(hint)
	{
	case kReadable : entry.events = POLLIN; break;
	case kWritable : entry.events = POLLOUT; break;
	case kAnyError : entry.events = POLLPRI; break;
	}

	int result = ::poll (&entry, 1, timeout < 0 ? -1 : timeout);
	if(result < 0 || (entry.revents & POLLNVAL))
		return SOCKET_ERROR;

	if(checkForError ())
		return SOCKET_ERROR;

	// report the same conditions as select() (read, write and except sets)
	switch(hint)
	{
	case kReadable : if(entry.revents & (POLLIN | POLLHUP | POLLERR)) return 1; break;
	case kWritable : if(entry.revents & (POLLOUT | POLLERR)) return 1; break;
	case kAnyError : if(entry.revents & POLLPRI) return 1; break;
	}

	return 0;
}

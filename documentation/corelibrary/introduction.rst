############
Introduction
############

The Core Library is a self-contained part of Crystal Class Library (CCL). It can be used for small cross-platform software projects, or for application development on RTOS-based embedded platforms with limited memory and processing resources. It follows the same design principles as CCL, making it easy for developers to move between firmware and desktop/mobile app development.

The library has a dedicated low-level platform abstraction layer, which makes adding support for new platforms straightforward. As of 2026, the following platforms are supported out of the box:

- Windows (based on Win32)
- macOS and iOS/iPadOS (based on Cocoa)
- Linux (desktop and embedded)
- Android (via JNI, requires the full CCL framework)
- WebAssembly (based on Emscripten)
- Zephyr
- Azure RTOS
- Little Kernel
- CMSIS RTOS
- CrossWorks Tasking Library (CTL)

The first version of CCL was created by Matthias Juwan in 1999. The framework is distributed and maintained by CCL Software Licensing GmbH, with PreSonus contributing to its development since 2009. For more information, including licensing terms, visit `ccl.dev <https://ccl.dev>`_.

=============================
Relation between Core and CCL
=============================

Most classes in the :cref:`Core` namespace are either imported into the :cref:`CCL` namespace or serve as base classes for their equivalents in CCL. Any changes made to :cref:`Core` classes must be checked for compatibility with CCL. The naming scheme and folder structure might seem a little awkward at first, but they reflect the relationships between the framework libraries and avoid name clashes at the class and file name level.

Here's a quick, non-exhaustive overview of the folder and library relationships:

- Files in ``core/public`` can be included from ``ccl/public``
- Files in ``core/gui`` correspond to the **cclgui** dynamic library
- Files in ``core/system`` correspond to the **cclsystem** dynamic library
- Files in ``core/network`` correspond to the **cclnet** dynamic library
- Files in ``core/text`` correspond to the **ccltext** dynamic library


Core::Portable
==============

Contains classes for standalone use (without the full CCL framework) or for use on embedded systems. The implementations are platform-agnostic and use simplified equivalents of CCL types to suit firmware development.


Core::Platform
==============

Contains abstractions for APIs that vary between platforms:

.. list-table::
   :widths: 30 70
   :header-rows: 1

   * - Path
     - Content
   * - *shared*
     - Common APIs.
   * - *[platform]*
     - Platform-specific classes wrapping native implementations.
   * - *shared/[library]*
     - Additional wrappers leveraging standard multi-platform libraries or interfaces (e.g. POSIX, OpenSSL, lwIP, CMSIS).

The available API subsets and their implementations are configured in *platform/corefeatures.h*.


Linking
=======

The Core Library is linked statically into **ccltext**, **cclsystem**, and **cclnet**, but it is typically not linked into individual applications. A desktop or mobile application can use classes from ``core/public`` directly. All other classes are internal implementation details of the framework; application code should use the public CCL APIs instead.

Examples:

- :cref:`Core::Threads` namespace is imported into :cref:`CCL::Threading` namespace
- :cref:`Core::Sockets` namespace is imported into :cref:`CCL::Net` namespace
- :cref:`Core::Text` namespace is imported into :cref:`CCL::Text` namespace
- :cref:`CCL::Threading::NativeThread` is derived from :cref:`Core::Threads::Thread`
- :cref:`CCL::Net::Socket` wraps a :cref:`Core::Sockets::Socket` instance
- :cref:`CCL::CString` is derived from :cref:`Core::CStringTraits`
- :cref:`CCL::MutableCString` is derived from :cref:`Core::MutableCStringTraits`
- :cref:`Core::Vector` and :cref:`Core::LinkedList` are imported directly into the :cref:`CCL` namespace

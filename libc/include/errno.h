#ifdef __cplusplus
extern "C" {
#endif

#ifndef _ERRNO_H
#define _ERRNO_H

extern int __errno;

#define errno __errno

#define EEXIST 1
#define EAGAIN 3
#define EINVAL 5
#define EBADF 7
#define ESPIPE 9
#define EIO 11
#define ENOENT 12
#define EACCES 13
#define ENOTSUP 14
#define ENOSYS 15
#define EROFS 16
#define ENOMEM 17
#define ENOSPC 18
#define EPERM 20
#define EBUSY 21
#define ENOEXEC 22
#define ECHILD 23
#define EADDRINUSE 24
#define ECONNABORTED 25
#define ETIMEDOUT 26
#define ECONNREFUSED 27

// Errors below are not thrown by kernel. They are thrown in libc itself.

#define EDOM 1000
#define EILSEQ 1001
#define ERANGE 1002

// Errors below are not implemented by NocturneOS, but used by UNIX.
// Kernel doesn't throw them, but those errors are used for
// UNIX/POSIX-compatibility.

#define EFAULT 2000
#define EFBIG 2001
#define EDEADLK 2003
#define E2BIG 2004
#define ESRCH 2006
#define ENXIO 2007
#define ENOTTY 2008
#define EPIPE 2009
#define ENODEV 2011
#define EXDEV 2012
#define EINTR 2013
#define EISDIR 2014
#define EMFILE 2015
#define EMLINK 2016
#define ENAMETOOLONG 2017
#define ENFILE 2018
#define ENOLCK 2019
#define ENOTDIR 2020
#define ENOTEMPTY 2021

#define EAFNOSUPPORT 3000
#define EISCONN 3001
#define ECONNRESET 3004
#define EADDRNOTAVAIL 3005
#define ENOMSG 3006
#define ENOBUFS 3007
#define ENOTSOCK 3008
#define EOPNOTSUPP 3009
#define ELOOP 3010
#define EPROTOTYPE 3011
#define EHOSTUNREACH 3012
#define EPROTONOSUPPORT 3014
#define EWOULDBLOCK 3015
#define EINPROGRESS 3016
#define ENOTCONN 3017
#define ENETRESET 3018
#define EMSGSIZE 3019
#define EALREADY 3021

#endif

#ifdef __cplusplus
}
#endif

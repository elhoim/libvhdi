/*
 * Function hooks for testing
 *
 * Copyright (C) 2012-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#if !defined( _VHDI_TEST_FUNCTION_HOOKS_H )
#define _VHDI_TEST_FUNCTION_HOOKS_H

#include <common.h>

#if defined( __cplusplus )
extern "C" {
#endif

#if defined( HAVE_MEMORY_TESTS )

/* Function hooks only support aarch64, x86 or x86-64 architectures
 */
#if defined( __aarch64__ ) || defined( __x86__ ) || defined( __x86_64__ )

/* Function hooks cannot be used in combination with DLLs or CygWin
 */
#if !defined( LIBVHDI_DLL_IMPORT ) && !defined( __CYGWIN__ )

/* Function hooks require dlsym and cannot be used with clang
 */
#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) && !defined( __clang__ )

#define VHDI_TEST_FUNCTION_HOOKS	1

#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) && !defined( __clang__ ) */
#endif /* !defined( LIBVHDI_DLL_IMPORT ) && !defined( __CYGWIN__ ) */
#endif /* defined( __aarch64__ ) || defined( __x86__ ) || defined( __x86_64__ ) */
#endif /* defined( HAVE_MEMORY_TESTS ) */

#if defined( VHDI_TEST_FUNCTION_HOOKS )

#if defined( HAVE_BINDTEXTDOMAIN )

extern int vhdi_test_bindtextdomain_attempts_before_fail;

#endif /* defined( HAVE_BINDTEXTDOMAIN ) */

#if defined( HAVE_CLOCK_GETTIME )

extern int vhdi_test_clock_gettime_attempts_before_fail;

#endif /* defined( HAVE_CLOCK_GETTIME ) */

extern int vhdi_test_fclose_attempts_before_fail;

extern int vhdi_test_fprintf_attempts_before_fail;

#if defined( HAVE_LOCALE_H )

extern int vhdi_test_localeconv_attempts_before_fail;

#endif /* defined( HAVE_LOCALE_H ) */

#if defined( HAVE_PTHREAD_H ) && !defined( WINAPI )

extern int vhdi_test_pthread_rwlock_destroy_attempts_before_fail;

extern int vhdi_test_pthread_rwlock_init_attempts_before_fail;

extern int vhdi_test_pthread_rwlock_rdlock_attempts_before_fail;

extern int vhdi_test_pthread_rwlock_unlock_attempts_before_fail;

extern int vhdi_test_pthread_rwlock_wrlock_attempts_before_fail;

#endif /* defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) */

extern int vhdi_test_setvbuf_attempts_before_fail;

extern int vhdi_test_signal_attempts_before_fail;

#endif /* defined( VHDI_TEST_FUNCTION_HOOKS ) */

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _VHDI_TEST_FUNCTION_HOOKS_H ) */

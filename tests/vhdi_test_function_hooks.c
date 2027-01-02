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

#include <common.h>
#include <types.h>

#if defined( HAVE_SIGNAL_H )
#include <signal.h>
#endif

#if defined( HAVE_STDIO_H )
#include <stdio.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define VHDI_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>
#include <stdarg.h>

#if defined( HAVE_PTHREAD_H ) && !defined( WINAPI )
#include <errno.h>
#include <pthread.h>
#endif

#if defined( HAVE_BINDTEXTDOMAIN )
#include <libintl.h>
#endif

#if defined( HAVE_CLOCK_GETTIME )
#include <time.h>
#endif

#if defined( HAVE_LOCALE_H )
#include <locale.h>
#endif

#if defined( VHDI_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef VHDI_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "vhdi_test_function_hooks.h"

#if defined( VHDI_TEST_FUNCTION_HOOKS )

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )

static int (*vhdi_test_real_vfprintf)( FILE *, const char *, va_list ) = NULL;
int vhdi_test_fprintf_attempts_before_fail                             = -1;

/* Custom fprintf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the number of characters printed or -1 on error
 */
int fprintf(
     FILE *stream,
     const char *format,
     ... )
{
	va_list argument_list;

	int result = 0;

	if( vhdi_test_real_vfprintf == NULL )
	{
		vhdi_test_real_vfprintf = dlsym(
		                           RTLD_NEXT,
		                           "vfprintf" );

		if( vhdi_test_real_vfprintf == NULL )
		{
			return( -1 );
		}
	}
	if( vhdi_test_fprintf_attempts_before_fail == 0 )
	{
		vhdi_test_fprintf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( vhdi_test_fprintf_attempts_before_fail > 0 )
	{
		vhdi_test_fprintf_attempts_before_fail--;
	}
	va_start(
	 argument_list,
	 format );

	result = vhdi_test_real_vfprintf(
	          stream,
	          format,
	          argument_list );

	va_end(
	 argument_list );

	return( result );
}

static int (*vhdi_test_real_fclose)( FILE * ) = NULL;
int vhdi_test_fclose_attempts_before_fail     = -1;

/* Custom fclose for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or EOF on error
 */
int fclose(
     FILE *stream )
{
	if( vhdi_test_real_fclose == NULL )
	{
		vhdi_test_real_fclose = dlsym(
		                         RTLD_NEXT,
		                         "fclose" );

		if( vhdi_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( vhdi_test_fclose_attempts_before_fail == 0 )
	{
		vhdi_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( vhdi_test_fclose_attempts_before_fail > 0 )
	{
		vhdi_test_fclose_attempts_before_fail--;
	}
	return( vhdi_test_real_fclose(
	         stream ) );
}

#if defined( HAVE_BINDTEXTDOMAIN )

static char *(*vhdi_test_real_bindtextdomain)( const char *, const char * ) = NULL;
int vhdi_test_bindtextdomain_attempts_before_fail                           = -1;

/* Custom bindtextdomain for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the directory name or NULL on error
 */
char *bindtextdomain(
     const char *domain_name,
     const char *directory_name )
{
	if( vhdi_test_real_bindtextdomain == NULL )
	{
		vhdi_test_real_bindtextdomain = dlsym(
		                                 RTLD_NEXT,
		                                 "bindtextdomain" );

		if( vhdi_test_real_bindtextdomain == NULL )
		{
			return( NULL );
		}
	}
	if( vhdi_test_bindtextdomain_attempts_before_fail == 0 )
	{
		vhdi_test_bindtextdomain_attempts_before_fail = -1;

		return( NULL );
	}
	else if( vhdi_test_bindtextdomain_attempts_before_fail > 0 )
	{
		vhdi_test_bindtextdomain_attempts_before_fail--;
	}
	return( vhdi_test_real_bindtextdomain(
	         domain_name,
	         directory_name ) );
}

#endif /* defined( HAVE_BINDTEXTDOMAIN ) */

#if defined( HAVE_CLOCK_GETTIME )

static int (*vhdi_test_real_clock_gettime)( clockid_t, struct timespec * ) = NULL;
int vhdi_test_clock_gettime_attempts_before_fail                           = -1;

/* Custom clock_gettime for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or -1 on error
 */
int clock_gettime(
     clockid_t clock_identifier,
     struct timespec *time_structure )
{
	if( vhdi_test_real_clock_gettime == NULL )
	{
		vhdi_test_real_clock_gettime = dlsym(
		                                RTLD_NEXT,
		                                "clock_gettime" );

		if( vhdi_test_real_clock_gettime == NULL )
		{
			return( -1 );
		}
	}
	if( vhdi_test_clock_gettime_attempts_before_fail == 0 )
	{
		vhdi_test_clock_gettime_attempts_before_fail = -1;

		return( -1 );
	}
	else if( vhdi_test_clock_gettime_attempts_before_fail > 0 )
	{
		vhdi_test_clock_gettime_attempts_before_fail--;
	}
	return( vhdi_test_real_clock_gettime(
	         clock_identifier,
	         time_structure ) );
}

#endif /* defined( HAVE_CLOCK_GETTIME ) */

#if defined( HAVE_LOCALE_H )

static struct lconv *(*vhdi_test_real_localeconv)( void ) = NULL;
int vhdi_test_localeconv_attempts_before_fail             = -1;

/* Custom localeconv for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the locale values or NULL on error
 */
struct lconv *localeconv(
     void )
{
	if( vhdi_test_real_localeconv == NULL )
	{
		vhdi_test_real_localeconv = dlsym(
		                             RTLD_NEXT,
		                             "localeconv" );

		if( vhdi_test_real_localeconv == NULL )
		{
			return( NULL );
		}
	}
	if( vhdi_test_localeconv_attempts_before_fail == 0 )
	{
		vhdi_test_localeconv_attempts_before_fail = -1;

		return( NULL );
	}
	else if( vhdi_test_localeconv_attempts_before_fail > 0 )
	{
		vhdi_test_localeconv_attempts_before_fail--;
	}
	return( vhdi_test_real_localeconv( ) );
}

#endif /* defined( HAVE_LOCALE_H ) */

static int (*vhdi_test_real_setvbuf)( FILE *, char *, int, size_t ) = NULL;
int vhdi_test_setvbuf_attempts_before_fail                          = -1;

/* Custom setvbuf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or non-zero on error
 */
int setvbuf(
     FILE *stream,
     char *buffer,
     int mode,
     size_t size )
{
	if( vhdi_test_real_setvbuf == NULL )
	{
		vhdi_test_real_setvbuf = dlsym(
		                          RTLD_NEXT,
		                          "setvbuf" );

		if( vhdi_test_real_setvbuf == NULL )
		{
			return( EOF );
		}
	}
	if( vhdi_test_setvbuf_attempts_before_fail == 0 )
	{
		vhdi_test_setvbuf_attempts_before_fail = -1;

		return( EOF );
	}
	else if( vhdi_test_setvbuf_attempts_before_fail > 0 )
	{
		vhdi_test_setvbuf_attempts_before_fail--;
	}
	return( vhdi_test_real_setvbuf(
	         stream,
	         buffer,
	         mode,
	         size ) );
}

#if defined( HAVE_PTHREAD_H ) && !defined( WINAPI )

static int (*vhdi_test_real_pthread_rwlock_destroy)( pthread_rwlock_t * ) = NULL;
int vhdi_test_pthread_rwlock_destroy_attempts_before_fail                 = -1;

/* Custom pthread_rwlock_destroy for testing function error cases
 * The real function is called as well, so that the state of the lock is maintained
 * Returns 0 on success or an error number
 */
int pthread_rwlock_destroy(
     pthread_rwlock_t *rwlock )
{
	int result = 0;

	if( vhdi_test_real_pthread_rwlock_destroy == NULL )
	{
		vhdi_test_real_pthread_rwlock_destroy = dlsym(
		                                         RTLD_NEXT,
		                                         "pthread_rwlock_destroy" );

		if( vhdi_test_real_pthread_rwlock_destroy == NULL )
		{
			return( EINVAL );
		}
	}
	result = vhdi_test_real_pthread_rwlock_destroy(
	          rwlock );

	if( vhdi_test_pthread_rwlock_destroy_attempts_before_fail == 0 )
	{
		vhdi_test_pthread_rwlock_destroy_attempts_before_fail = -1;

		return( EINVAL );
	}
	else if( vhdi_test_pthread_rwlock_destroy_attempts_before_fail > 0 )
	{
		vhdi_test_pthread_rwlock_destroy_attempts_before_fail--;
	}
	return( result );
}

static int (*vhdi_test_real_pthread_rwlock_init)( pthread_rwlock_t *, const pthread_rwlockattr_t * ) = NULL;
int vhdi_test_pthread_rwlock_init_attempts_before_fail                                               = -1;

/* Custom pthread_rwlock_init for testing function error cases
 * Returns 0 on success or an error number
 */
int pthread_rwlock_init(
     pthread_rwlock_t *rwlock,
     const pthread_rwlockattr_t *attributes )
{
	if( vhdi_test_real_pthread_rwlock_init == NULL )
	{
		vhdi_test_real_pthread_rwlock_init = dlsym(
		                                      RTLD_NEXT,
		                                      "pthread_rwlock_init" );

		if( vhdi_test_real_pthread_rwlock_init == NULL )
		{
			return( EINVAL );
		}
	}
	if( vhdi_test_pthread_rwlock_init_attempts_before_fail == 0 )
	{
		vhdi_test_pthread_rwlock_init_attempts_before_fail = -1;

		return( EINVAL );
	}
	else if( vhdi_test_pthread_rwlock_init_attempts_before_fail > 0 )
	{
		vhdi_test_pthread_rwlock_init_attempts_before_fail--;
	}
	return( vhdi_test_real_pthread_rwlock_init(
	         rwlock,
	         attributes ) );
}

static int (*vhdi_test_real_pthread_rwlock_rdlock)( pthread_rwlock_t * ) = NULL;
int vhdi_test_pthread_rwlock_rdlock_attempts_before_fail                 = -1;

/* Custom pthread_rwlock_rdlock for testing function error cases
 * Returns 0 on success or an error number
 */
int pthread_rwlock_rdlock(
     pthread_rwlock_t *rwlock )
{
	if( vhdi_test_real_pthread_rwlock_rdlock == NULL )
	{
		vhdi_test_real_pthread_rwlock_rdlock = dlsym(
		                                        RTLD_NEXT,
		                                        "pthread_rwlock_rdlock" );

		if( vhdi_test_real_pthread_rwlock_rdlock == NULL )
		{
			return( EINVAL );
		}
	}
	if( vhdi_test_pthread_rwlock_rdlock_attempts_before_fail == 0 )
	{
		vhdi_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		return( EINVAL );
	}
	else if( vhdi_test_pthread_rwlock_rdlock_attempts_before_fail > 0 )
	{
		vhdi_test_pthread_rwlock_rdlock_attempts_before_fail--;
	}
	return( vhdi_test_real_pthread_rwlock_rdlock(
	         rwlock ) );
}

static int (*vhdi_test_real_pthread_rwlock_unlock)( pthread_rwlock_t * ) = NULL;
int vhdi_test_pthread_rwlock_unlock_attempts_before_fail                 = -1;

/* Custom pthread_rwlock_unlock for testing function error cases
 * The real function is called as well, so that the state of the lock is maintained
 * Returns 0 on success or an error number
 */
int pthread_rwlock_unlock(
     pthread_rwlock_t *rwlock )
{
	int result = 0;

	if( vhdi_test_real_pthread_rwlock_unlock == NULL )
	{
		vhdi_test_real_pthread_rwlock_unlock = dlsym(
		                                        RTLD_NEXT,
		                                        "pthread_rwlock_unlock" );

		if( vhdi_test_real_pthread_rwlock_unlock == NULL )
		{
			return( EINVAL );
		}
	}
	result = vhdi_test_real_pthread_rwlock_unlock(
	          rwlock );

	if( vhdi_test_pthread_rwlock_unlock_attempts_before_fail == 0 )
	{
		vhdi_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		return( EINVAL );
	}
	else if( vhdi_test_pthread_rwlock_unlock_attempts_before_fail > 0 )
	{
		vhdi_test_pthread_rwlock_unlock_attempts_before_fail--;
	}
	return( result );
}

static int (*vhdi_test_real_pthread_rwlock_wrlock)( pthread_rwlock_t * ) = NULL;
int vhdi_test_pthread_rwlock_wrlock_attempts_before_fail                 = -1;

/* Custom pthread_rwlock_wrlock for testing function error cases
 * Returns 0 on success or an error number
 */
int pthread_rwlock_wrlock(
     pthread_rwlock_t *rwlock )
{
	if( vhdi_test_real_pthread_rwlock_wrlock == NULL )
	{
		vhdi_test_real_pthread_rwlock_wrlock = dlsym(
		                                        RTLD_NEXT,
		                                        "pthread_rwlock_wrlock" );

		if( vhdi_test_real_pthread_rwlock_wrlock == NULL )
		{
			return( EINVAL );
		}
	}
	if( vhdi_test_pthread_rwlock_wrlock_attempts_before_fail == 0 )
	{
		vhdi_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		return( EINVAL );
	}
	else if( vhdi_test_pthread_rwlock_wrlock_attempts_before_fail > 0 )
	{
		vhdi_test_pthread_rwlock_wrlock_attempts_before_fail--;
	}
	return( vhdi_test_real_pthread_rwlock_wrlock(
	         rwlock ) );
}

#endif /* defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) */

#if defined( HAVE_SIGNAL_H )

/* The type of a signal handler function
 */
typedef void (*vhdi_test_sighandler_t)( int );

static vhdi_test_sighandler_t (*vhdi_test_real_signal)( int, vhdi_test_sighandler_t ) = NULL;
int vhdi_test_signal_attempts_before_fail                                             = -1;

/* Custom signal for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the previous handler on success or SIG_ERR on error
 */
vhdi_test_sighandler_t signal(
                        int signum,
                        vhdi_test_sighandler_t handler )
{
	if( vhdi_test_real_signal == NULL )
	{
		vhdi_test_real_signal = dlsym(
		                         RTLD_NEXT,
		                         "signal" );

		if( vhdi_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( vhdi_test_signal_attempts_before_fail == 0 )
	{
		vhdi_test_signal_attempts_before_fail = -1;

		return( SIG_ERR );
	}
	else if( vhdi_test_signal_attempts_before_fail > 0 )
	{
		vhdi_test_signal_attempts_before_fail--;
	}
	return( vhdi_test_real_signal(
	         signum,
	         handler ) );
}

#endif /* defined( HAVE_SIGNAL_H ) */
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */
#endif /* defined( VHDI_TEST_FUNCTION_HOOKS ) */

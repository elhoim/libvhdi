/*
 * Tools mount_fuse functions test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_FCNTL_H ) || defined( WINAPI )
#include <fcntl.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vhdi_test_function_hooks.h"
#include "vhdi_test_libcerror.h"
#include "vhdi_test_libvhdi.h"
#include "vhdi_test_macros.h"
#include "vhdi_test_memory.h"
#include "vhdi_test_unused.h"

#include "../vhditools/mount_file_system.h"
#include "../vhditools/mount_fuse.h"
#include "../vhditools/mount_handle.h"
#include "../vhditools/vhditools_libcdata.h"

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )
#include "../libvhdi/libvhdi_file.h"
#endif

/* The mount handle used by the mount_fuse functions
 */
mount_handle_t *vhdimount_mount_handle = NULL;

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

#define VHDI_TEST_TOOLS_MOUNT_FUSE_FILENAME	"vhdi_test_tools_mount_fuse.vhd"

/* The directory entries added by readdir
 */
typedef struct vhdi_test_tools_mount_fuse_entries vhdi_test_tools_mount_fuse_entries_t;

struct vhdi_test_tools_mount_fuse_entries
{
	char names[ 4 ][ 16 ];
	int number_of_entries;
	int fail_at_entry;
};

/* Adds a directory entry
 * Returns 0 if successful or 1 if not
 */
#if defined( HAVE_LIBFUSE3 )
static int vhdi_test_tools_mount_fuse_filler(
            void *buffer,
            const char *name,
            const mount_fuse_stat_t *stat_info VHDI_TEST_ATTRIBUTE_UNUSED,
            off_t offset VHDI_TEST_ATTRIBUTE_UNUSED,
            enum fuse_fill_dir_flags flags VHDI_TEST_ATTRIBUTE_UNUSED )
#else
static int vhdi_test_tools_mount_fuse_filler(
            void *buffer,
            const char *name,
            const mount_fuse_stat_t *stat_info VHDI_TEST_ATTRIBUTE_UNUSED,
            off_t offset VHDI_TEST_ATTRIBUTE_UNUSED )
#endif
{
	vhdi_test_tools_mount_fuse_entries_t *entries = (vhdi_test_tools_mount_fuse_entries_t *) buffer;
	int name_index                                = 0;

	VHDI_TEST_UNREFERENCED_PARAMETER( stat_info )
	VHDI_TEST_UNREFERENCED_PARAMETER( offset )

#if defined( HAVE_LIBFUSE3 )
	VHDI_TEST_UNREFERENCED_PARAMETER( flags )
#endif
	if( ( entries->number_of_entries == entries->fail_at_entry )
	 || ( entries->number_of_entries >= 4 ) )
	{
		return( 1 );
	}
	/* Copy byte by byte so that this does not depend on the memory functions
	 */
	for( name_index = 0;
	     name_index < 15;
	     name_index++ )
	{
		entries->names[ entries->number_of_entries ][ name_index ] = name[ name_index ];

		if( name[ name_index ] == 0 )
		{
			break;
		}
	}
	entries->names[ entries->number_of_entries ][ 15 ] = 0;

	entries->number_of_entries++;

	return( 0 );
}

/* Calls mount_fuse_readdir
 * Returns the result of mount_fuse_readdir
 */
static int vhdi_test_tools_mount_fuse_call_readdir(
            const char *path,
            vhdi_test_tools_mount_fuse_entries_t *entries,
            mount_fuse_fill_dir_t filler,
            struct fuse_file_info *file_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_readdir(
	         path,
	         (void *) entries,
	         filler,
	         0,
	         file_info,
	         (enum fuse_readdir_flags) 0 ) );
#else
	return( mount_fuse_readdir(
	         path,
	         (void *) entries,
	         filler,
	         0,
	         file_info ) );
#endif
}

/* Calls mount_fuse_getattr
 * Returns the result of mount_fuse_getattr
 */
static int vhdi_test_tools_mount_fuse_call_getattr(
            const char *path,
            mount_fuse_stat_t *stat_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_getattr(
	         path,
	         stat_info,
	         NULL ) );
#else
	return( mount_fuse_getattr(
	         path,
	         stat_info ) );
#endif
}

/* Writes a fixed VHD image of 4096 bytes with 0xba followed by 0xbb in the second sector
 * Returns 1 if successful or -1 on error
 */
static int vhdi_test_tools_mount_fuse_write_image(
            void )
{
	uint8_t data[ 4608 ];

	FILE *file_stream = NULL;
	uint8_t *footer   = NULL;
	size_t data_index = 0;
	size_t write_size = 0;
	uint32_t checksum = 0;

	if( memory_set(
	     data,
	     0,
	     4608 ) == NULL )
	{
		return( -1 );
	}
	for( data_index = 512;
	     data_index < 1024;
	     data_index++ )
	{
		data[ data_index ] = 0xbb;
	}
	data[ 512 ] = 0xba;

	footer = &( data[ 4096 ] );

	for( data_index = 0;
	     data_index < 8;
	     data_index++ )
	{
		footer[ data_index ] = (uint8_t) "conectix"[ data_index ];
	}
	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 12 ] ),
	 0x00010000UL );
	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 16 ] ),
	 (uint64_t) 0xffffffffffffffffULL );
	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 40 ] ),
	 (uint64_t) 4096 );
	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 48 ] ),
	 (uint64_t) 4096 );
	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 60 ] ),
	 LIBVHDI_DISK_TYPE_FIXED );

	for( data_index = 0;
	     data_index < 512;
	     data_index++ )
	{
		checksum += footer[ data_index ];
	}
	checksum = ~checksum;

	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 64 ] ),
	 checksum );

	file_stream = file_stream_open(
	               VHDI_TEST_TOOLS_MOUNT_FUSE_FILENAME,
	               "wb" );

	if( file_stream == NULL )
	{
		return( -1 );
	}
	write_size = fwrite(
	              data,
	              1,
	              4608,
	              file_stream );

	if( ( file_stream_close(
	       file_stream ) != 0 )
	 || ( write_size != 4608 ) )
	{
		return( -1 );
	}
	return( 1 );
}

/* Creates the mount handle and opens the image
 * Returns 1 if successful or -1 on error
 */
static int vhdi_test_tools_mount_fuse_open_mount_handle(
            void )
{
	if( mount_handle_initialize(
	     &vhdimount_mount_handle,
	     NULL ) != 1 )
	{
		return( -1 );
	}
	if( mount_handle_set_path_prefix(
	     vhdimount_mount_handle,
	     _SYSTEM_STRING( "/vhdi" ),
	     6,
	     NULL ) != 1 )
	{
		return( -1 );
	}
	if( mount_handle_open(
	     vhdimount_mount_handle,
	     _SYSTEM_STRING( VHDI_TEST_TOOLS_MOUNT_FUSE_FILENAME ),
	     NULL ) != 1 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Closes and frees the mount handle
 * Returns 1 if successful or -1 on error
 */
static int vhdi_test_tools_mount_fuse_free_mount_handle(
            void )
{
	if( mount_handle_close(
	     vhdimount_mount_handle,
	     NULL ) != 0 )
	{
		return( -1 );
	}
	if( mount_handle_free(
	     &vhdimount_mount_handle,
	     NULL ) != 1 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Disables failing functions and frees the mount handle after a failed test
 */
static void vhdi_test_tools_mount_fuse_reset(
             void )
{
#if defined( HAVE_VHDI_TEST_MEMORY )
	vhdi_test_malloc_attempts_before_fail = -1;
	vhdi_test_memset_attempts_before_fail = -1;
	vhdi_test_memcpy_attempts_before_fail = -1;
#endif
#if defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) && defined( HAVE_MULTI_THREAD_SUPPORT )
	vhdi_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
#endif
	if( vhdimount_mount_handle != NULL )
	{
		mount_handle_free(
		 &vhdimount_mount_handle,
		 NULL );
	}
}

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

/* Sets the media size of the first file of the mount handle
 */
static void vhdi_test_tools_mount_fuse_set_media_size(
             size64_t media_size )
{
	libvhdi_file_t *vhdi_file = NULL;

	if( mount_file_system_get_file_by_index(
	     vhdimount_mount_handle->file_system,
	     0,
	     &vhdi_file,
	     NULL ) == 1 )
	{
		( (libvhdi_internal_file_t *) vhdi_file )->io_handle->media_size = media_size;
	}
}

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */

/* Tests the mount_fuse_set_stat_info function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_mount_fuse_set_stat_info(
     void )
{
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( memory_set(
	     &stat_info,
	     0,
	     sizeof( mount_fuse_stat_t ) ) == NULL )
	{
		goto on_error;
	}
	result = mount_fuse_set_stat_info(
	          &stat_info,
	          1024,
	          0x8124,
	          (int64_t) 2000000000,
	          (int64_t) 3000000000,
	          (int64_t) 4000000000,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if !defined( __APPLE__ )
	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 1024 );

	VHDI_TEST_ASSERT_EQUAL_UINT32(
	 "stat_info.st_mode",
	 (uint32_t) stat_info.st_mode,
	 (uint32_t) 0x8124 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 1 );

	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_atime",
	 (int64_t) stat_info.st_atime,
	 (int64_t) 2 );

	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_ctime",
	 (int64_t) stat_info.st_ctime,
	 (int64_t) 3 );

	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mtime",
	 (int64_t) stat_info.st_mtime,
	 (int64_t) 4 );

#endif /* !defined( __APPLE__ ) */

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          0,
	          0x416d,
	          (int64_t) 2000000000,
	          (int64_t) 3000000000,
	          (int64_t) 4000000000,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if !defined( __APPLE__ )
	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 0 );

	VHDI_TEST_ASSERT_EQUAL_UINT32(
	 "stat_info.st_mode",
	 (uint32_t) stat_info.st_mode,
	 (uint32_t) 0x416d );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 2 );

#endif /* !defined( __APPLE__ ) */

	result = mount_fuse_set_stat_info(
	          NULL,
	          0,
	          0x8124,
	          (int64_t) 2000000000,
	          (int64_t) 3000000000,
	          (int64_t) 4000000000,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          (size64_t) UINT64_MAX,
	          0x8124,
	          (int64_t) 2000000000,
	          (int64_t) 3000000000,
	          (int64_t) 4000000000,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if !defined( __APPLE__ )
	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 0 );

	VHDI_TEST_ASSERT_EQUAL_UINT32(
	 "stat_info.st_mode",
	 (uint32_t) stat_info.st_mode,
	 (uint32_t) 0x416d );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 2 );

#endif /* !defined( __APPLE__ ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_fuse_filldir function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_mount_fuse_filldir(
     void )
{
	mount_fuse_stat_t stat_info;

	vhdi_test_tools_mount_fuse_entries_t entries;

	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

	result = vhdi_test_tools_mount_fuse_open_mount_handle();

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	entries.number_of_entries = 0;
	entries.fail_at_entry     = -1;

	result = mount_handle_get_file_entry_by_path(
	          vhdimount_mount_handle,
	          _SYSTEM_STRING( "/vhdi1" ),
	          &file_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_fuse_filldir(
	          (void *) &entries,
	          &vhdi_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
	          file_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "entries.number_of_entries",
	 entries.number_of_entries,
	 1 );

#if !defined( __APPLE__ )
	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 4096 );

#endif /* !defined( __APPLE__ ) */

	result = mount_fuse_filldir(
	          (void *) &entries,
	          NULL,
	          "name",
	          &stat_info,
	          file_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test with a file entry without a file system, so that the access time cannot be retrieved
	 */
	file_system             = file_entry->file_system;
	file_entry->file_system = NULL;

	result = mount_fuse_filldir(
	          (void *) &entries,
	          &vhdi_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
	          file_entry,
	          &error );

	file_entry->file_system = file_system;

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) && defined( HAVE_MULTI_THREAD_SUPPORT )

	/* Test with the media size that cannot be retrieved
	 */
	vhdi_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = mount_fuse_filldir(
	          (void *) &entries,
	          &vhdi_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
	          file_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	vhdi_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

	libcerror_error_free(
	 &error );

#endif /* defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) && defined( HAVE_MULTI_THREAD_SUPPORT ) */

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

	/* Test with a media size that does not fit in the stat info
	 */
	vhdi_test_tools_mount_fuse_set_media_size(
	 (size64_t) UINT64_MAX );

	result = mount_fuse_filldir(
	          (void *) &entries,
	          &vhdi_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
	          file_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "entries.number_of_entries",
	 entries.number_of_entries,
	 1 );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_tools_mount_fuse_free_mount_handle();

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	vhdi_test_tools_mount_fuse_reset();

	return( 0 );
}

/* Tests the mount_fuse_open and mount_fuse_release functions
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_mount_fuse_open(
     void )
{
	struct fuse_file_info file_info;

	int result = 0;

	result = vhdi_test_tools_mount_fuse_open_mount_handle();

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( memory_set(
	     &file_info,
	     0,
	     sizeof( struct fuse_file_info ) ) == NULL )
	{
		goto on_error;
	}
	file_info.flags = O_RDONLY;

	result = mount_fuse_open(
	          NULL,
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/vhdi1",
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/bogus",
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	file_info.flags = O_WRONLY;

	result = mount_fuse_open(
	          "/vhdi1",
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EACCES );

	file_info.flags = O_RDONLY;

	result = mount_fuse_open(
	          "/vhdi1",
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VHDI_TEST_ASSERT_NOT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	result = mount_fuse_open(
	          "/vhdi1",
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          NULL,
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/vhdi1",
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/vhdi1",
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VHDI_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	result = mount_fuse_release(
	          "/vhdi1",
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vhdi_test_tools_mount_fuse_free_mount_handle();

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	vhdi_test_tools_mount_fuse_reset();

	return( 0 );
}

/* Tests the mount_fuse_opendir and mount_fuse_releasedir functions
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_mount_fuse_opendir(
     void )
{
	struct fuse_file_info file_info;

	int result = 0;

	result = vhdi_test_tools_mount_fuse_open_mount_handle();

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( memory_set(
	     &file_info,
	     0,
	     sizeof( struct fuse_file_info ) ) == NULL )
	{
		goto on_error;
	}
	file_info.flags = O_RDONLY;

	result = mount_fuse_opendir(
	          NULL,
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/bogus",
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VHDI_TEST_ASSERT_NOT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          NULL,
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VHDI_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vhdi_test_tools_mount_fuse_free_mount_handle();

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	vhdi_test_tools_mount_fuse_reset();

	return( 0 );
}

/* Tests the mount_fuse_read function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_mount_fuse_read(
     void )
{
	struct fuse_file_info file_info;

	char buffer[ 16 ];

	int result = 0;

	result = vhdi_test_tools_mount_fuse_open_mount_handle();

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( memory_set(
	     &file_info,
	     0,
	     sizeof( struct fuse_file_info ) ) == NULL )
	{
		goto on_error;
	}
	file_info.flags = O_RDONLY;

	result = mount_fuse_read(
	          "/vhdi1",
	          buffer,
	          16,
	          0,
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/vhdi1",
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_read(
	          "/vhdi1",
	          buffer,
	          16,
	          512,
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 16 );

	VHDI_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 0 ]",
	 (uint8_t) buffer[ 0 ],
	 0xba );

	VHDI_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 1 ]",
	 (uint8_t) buffer[ 1 ],
	 0xbb );

	result = mount_fuse_read(
	          "/vhdi1",
	          buffer,
	          16,
	          4096,
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_read(
	          NULL,
	          buffer,
	          16,
	          0,
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/vhdi1",
	          buffer,
	          (size_t) INT_MAX + 1,
	          0,
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/vhdi1",
	          buffer,
	          16,
	          0,
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/vhdi1",
	          buffer,
	          16,
	          -1,
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_release(
	          "/vhdi1",
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vhdi_test_tools_mount_fuse_free_mount_handle();

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	vhdi_test_tools_mount_fuse_reset();

	return( 0 );
}

/* Tests the mount_fuse_getattr function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_mount_fuse_getattr(
     void )
{
	mount_fuse_stat_t stat_info;

	system_character_t *path_prefix = NULL;
	int result                      = 0;

	result = vhdi_test_tools_mount_fuse_open_mount_handle();

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_tools_mount_fuse_call_getattr(
	          "/",
	          &stat_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if !defined( __APPLE__ )
	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 0 );

	VHDI_TEST_ASSERT_EQUAL_UINT32(
	 "stat_info.st_mode",
	 (uint32_t) stat_info.st_mode,
	 (uint32_t) ( S_IFDIR | 0555 ) );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 2 );

#endif /* !defined( __APPLE__ ) */

	result = vhdi_test_tools_mount_fuse_call_getattr(
	          "/vhdi1",
	          &stat_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if !defined( __APPLE__ )
	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 4096 );

	VHDI_TEST_ASSERT_EQUAL_UINT32(
	 "stat_info.st_mode",
	 (uint32_t) stat_info.st_mode,
	 (uint32_t) ( S_IFREG | 0444 ) );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 1 );

	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mtime",
	 (int64_t) stat_info.st_mtime,
	 (int64_t) ( vhdimount_mount_handle->file_system->mounted_timestamp / 1000000000 ) );

#endif /* !defined( __APPLE__ ) */

	result = vhdi_test_tools_mount_fuse_call_getattr(
	          "/bogus",
	          &stat_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = vhdi_test_tools_mount_fuse_call_getattr(
	          NULL,
	          &stat_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = vhdi_test_tools_mount_fuse_call_getattr(
	          "/",
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test with a file system without a path prefix
	 */
	path_prefix                                      = vhdimount_mount_handle->file_system->path_prefix;
	vhdimount_mount_handle->file_system->path_prefix = NULL;

	result = vhdi_test_tools_mount_fuse_call_getattr(
	          "/vhdi1",
	          &stat_info );

	vhdimount_mount_handle->file_system->path_prefix = path_prefix;

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

#if defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) && defined( HAVE_MULTI_THREAD_SUPPORT )

	/* Test with the media size that cannot be retrieved
	 */
	vhdi_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = vhdi_test_tools_mount_fuse_call_getattr(
	          "/vhdi1",
	          &stat_info );

	vhdi_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

#endif /* defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) && defined( HAVE_MULTI_THREAD_SUPPORT ) */

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

	/* Test with a media size that does not fit in the stat info
	 */
	vhdi_test_tools_mount_fuse_set_media_size(
	 (size64_t) UINT64_MAX );

	result = vhdi_test_tools_mount_fuse_call_getattr(
	          "/vhdi1",
	          &stat_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */

	result = vhdi_test_tools_mount_fuse_free_mount_handle();

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	vhdi_test_tools_mount_fuse_reset();

	return( 0 );
}

/* Tests the mount_fuse_readdir function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_mount_fuse_readdir(
     void )
{
	struct fuse_file_info file_info;

	vhdi_test_tools_mount_fuse_entries_t entries;

	libcdata_array_t *files_array = NULL;
	int number_of_calls = 0;
	int result          = 0;

#if defined( HAVE_VHDI_TEST_MEMORY )
	int test_number     = 0;
#endif

	result = vhdi_test_tools_mount_fuse_open_mount_handle();

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( memory_set(
	     &file_info,
	     0,
	     sizeof( struct fuse_file_info ) ) == NULL )
	{
		goto on_error;
	}
	entries.number_of_entries = 0;
	entries.fail_at_entry     = -1;

	result = vhdi_test_tools_mount_fuse_call_readdir(
	          "/",
	          &entries,
	          &vhdi_test_tools_mount_fuse_filler,
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vhdi_test_tools_mount_fuse_call_readdir(
	          "/",
	          &entries,
	          &vhdi_test_tools_mount_fuse_filler,
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "entries.number_of_entries",
	 entries.number_of_entries,
	 3 );

	result = narrow_string_compare(
	          entries.names[ 0 ],
	          ".",
	          2 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          entries.names[ 1 ],
	          "..",
	          3 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          entries.names[ 2 ],
	          "vhdi1",
	          6 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vhdi_test_tools_mount_fuse_call_readdir(
	          NULL,
	          &entries,
	          &vhdi_test_tools_mount_fuse_filler,
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = vhdi_test_tools_mount_fuse_call_readdir(
	          "/",
	          &entries,
	          &vhdi_test_tools_mount_fuse_filler,
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = vhdi_test_tools_mount_fuse_call_readdir(
	          "/",
	          &entries,
	          NULL,
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* Test with a directory entry that cannot be added
	 */
	for( number_of_calls = 0;
	     number_of_calls < 3;
	     number_of_calls++ )
	{
		entries.number_of_entries = 0;
		entries.fail_at_entry     = number_of_calls;

		result = vhdi_test_tools_mount_fuse_call_readdir(
		          "/",
		          &entries,
		          &vhdi_test_tools_mount_fuse_filler,
		          &file_info );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "entries.number_of_entries",
		 entries.number_of_entries,
		 number_of_calls );
	}
	entries.fail_at_entry = -1;

#if defined( HAVE_VHDI_TEST_MEMORY )

	/* Test with malloc failing, the first allocation is that of the stat info
	 * for which the return value is not checked
	 */
	for( test_number = 0;
	     test_number < 64;
	     test_number++ )
	{
		entries.number_of_entries             = 0;
		vhdi_test_malloc_attempts_before_fail = test_number;

		result = vhdi_test_tools_mount_fuse_call_readdir(
		          "/",
		          &entries,
		          &vhdi_test_tools_mount_fuse_filler,
		          &file_info );

		if( vhdi_test_malloc_attempts_before_fail != -1 )
		{
			vhdi_test_malloc_attempts_before_fail = -1;

			break;
		}
		if( test_number == 0 )
		{
			VHDI_TEST_ASSERT_EQUAL_INT(
			 "entries.number_of_entries",
			 entries.number_of_entries,
			 0 );
		}
		else
		{
			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -EIO );
		}
	}
	VHDI_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 64 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( OPTIMIZATION_DISABLED )

	/* Test with memset failing
	 */
	for( test_number = 0;
	     test_number < 64;
	     test_number++ )
	{
		entries.number_of_entries             = 0;
		vhdi_test_memset_attempts_before_fail = test_number;

		result = vhdi_test_tools_mount_fuse_call_readdir(
		          "/",
		          &entries,
		          &vhdi_test_tools_mount_fuse_filler,
		          &file_info );

		if( vhdi_test_memset_attempts_before_fail != -1 )
		{
			vhdi_test_memset_attempts_before_fail = -1;

			break;
		}
		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test with memcpy failing
	 */
	for( test_number = 0;
	     test_number < 64;
	     test_number++ )
	{
		entries.number_of_entries             = 0;
		vhdi_test_memcpy_attempts_before_fail = test_number;

		result = vhdi_test_tools_mount_fuse_call_readdir(
		          "/",
		          &entries,
		          &vhdi_test_tools_mount_fuse_filler,
		          &file_info );

		if( vhdi_test_memcpy_attempts_before_fail != -1 )
		{
			vhdi_test_memcpy_attempts_before_fail = -1;

			break;
		}
		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#endif /* defined( OPTIMIZATION_DISABLED ) */

#endif /* defined( HAVE_VHDI_TEST_MEMORY ) */

#if defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) && defined( HAVE_MULTI_THREAD_SUPPORT )

	/* Test with the media size of the sub file entry that cannot be retrieved
	 */
	entries.number_of_entries                            = 0;
	vhdi_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = vhdi_test_tools_mount_fuse_call_readdir(
	          "/",
	          &entries,
	          &vhdi_test_tools_mount_fuse_filler,
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	vhdi_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

#endif /* defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) && defined( HAVE_MULTI_THREAD_SUPPORT ) */

	/* Test with a missing files array
	 */
	entries.number_of_entries = 0;

	files_array                                      = vhdimount_mount_handle->file_system->files_array;
	vhdimount_mount_handle->file_system->files_array = NULL;

	result = vhdi_test_tools_mount_fuse_call_readdir(
	          "/",
	          &entries,
	          &vhdi_test_tools_mount_fuse_filler,
	          &file_info );

	vhdimount_mount_handle->file_system->files_array = files_array;

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test reading a file as a directory, which has no sub entries
	 */
	entries.number_of_entries = 0;

	result = mount_fuse_opendir(
	          "/vhdi1",
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vhdi_test_tools_mount_fuse_call_readdir(
	          "/vhdi1",
	          &entries,
	          &vhdi_test_tools_mount_fuse_filler,
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "entries.number_of_entries",
	 entries.number_of_entries,
	 2 );

	/* Test with the parent directory entry that cannot be added
	 */
	entries.number_of_entries = 0;
	entries.fail_at_entry     = 1;

	result = vhdi_test_tools_mount_fuse_call_readdir(
	          "/vhdi1",
	          &entries,
	          &vhdi_test_tools_mount_fuse_filler,
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	entries.fail_at_entry = -1;

#if defined( HAVE_VHDI_TEST_MEMORY )

	/* Test with the parent file entry that cannot be created
	 */
	vhdi_test_malloc_attempts_before_fail = 1;

	result = vhdi_test_tools_mount_fuse_call_readdir(
	          "/vhdi1",
	          &entries,
	          &vhdi_test_tools_mount_fuse_filler,
	          &file_info );

	if( vhdi_test_malloc_attempts_before_fail != -1 )
	{
		vhdi_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
#endif /* defined( HAVE_VHDI_TEST_MEMORY ) */

	result = mount_fuse_releasedir(
	          "/vhdi1",
	          &file_info );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vhdi_test_tools_mount_fuse_free_mount_handle();

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	vhdi_test_tools_mount_fuse_reset();

	return( 0 );
}

/* Tests the mount_fuse_destroy function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_mount_fuse_destroy(
     void )
{
	int result = 0;

	result = vhdi_test_tools_mount_fuse_open_mount_handle();

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	mount_fuse_destroy(
	 NULL );

	VHDI_TEST_ASSERT_IS_NULL(
	 "vhdimount_mount_handle",
	 vhdimount_mount_handle );

	/* Test without a mount handle
	 */
	mount_fuse_destroy(
	 NULL );

	VHDI_TEST_ASSERT_IS_NULL(
	 "vhdimount_mount_handle",
	 vhdimount_mount_handle );

	return( 1 );

on_error:
	vhdi_test_tools_mount_fuse_reset();

	return( 0 );
}

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc VHDI_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] VHDI_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc VHDI_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] VHDI_TEST_ATTRIBUTE_UNUSED )
#endif
{
	VHDI_TEST_UNREFERENCED_PARAMETER( argc )
	VHDI_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

	if( vhdi_test_tools_mount_fuse_write_image() != 1 )
	{
		goto on_error;
	}

	VHDI_TEST_RUN(
	 "mount_fuse_set_stat_info",
	 vhdi_test_tools_mount_fuse_set_stat_info );

	VHDI_TEST_RUN(
	 "mount_fuse_filldir",
	 vhdi_test_tools_mount_fuse_filldir );

	VHDI_TEST_RUN(
	 "mount_fuse_open",
	 vhdi_test_tools_mount_fuse_open );

	VHDI_TEST_RUN(
	 "mount_fuse_opendir",
	 vhdi_test_tools_mount_fuse_opendir );

	VHDI_TEST_RUN(
	 "mount_fuse_read",
	 vhdi_test_tools_mount_fuse_read );

	VHDI_TEST_RUN(
	 "mount_fuse_getattr",
	 vhdi_test_tools_mount_fuse_getattr );

	VHDI_TEST_RUN(
	 "mount_fuse_readdir",
	 vhdi_test_tools_mount_fuse_readdir );

	VHDI_TEST_RUN(
	 "mount_fuse_destroy",
	 vhdi_test_tools_mount_fuse_destroy );

	remove(
	 VHDI_TEST_TOOLS_MOUNT_FUSE_FILENAME );

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

on_error:
	remove(
	 VHDI_TEST_TOOLS_MOUNT_FUSE_FILENAME );

	return( EXIT_FAILURE );

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */
}

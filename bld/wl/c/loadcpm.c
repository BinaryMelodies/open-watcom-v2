/****************************************************************************
*
*                            Open Watcom Project
*
* Copyright (c) 2002-2025 The Open Watcom Contributors. All Rights Reserved.
*    Portions Copyright (c) 1983-2002 Sybase, Inc. All Rights Reserved.
*
*  ========================================================================
*
*    This file contains Original Code and/or Modifications of Original
*    Code as defined in and that are subject to the Sybase Open Watcom
*    Public License version 1.0 (the 'License'). You may not use this file
*    except in compliance with the License. BY USING THIS FILE YOU AGREE TO
*    ALL TERMS AND CONDITIONS OF THE LICENSE. A copy of the License is
*    provided with the Original Code and Modifications, and is also
*    available at www.sybase.com/developer/opensource.
*
*    The Original Code and all software distributed under the License are
*    distributed on an 'AS IS' basis, WITHOUT WARRANTY OF ANY KIND, EITHER
*    EXPRESS OR IMPLIED, AND SYBASE AND ALL CONTRIBUTORS HEREBY DISCLAIM
*    ALL SUCH WARRANTIES, INCLUDING WITHOUT LIMITATION, ANY WARRANTIES OF
*    MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE, QUIET ENJOYMENT OR
*    NON-INFRINGEMENT. Please see the License for the specific language
*    governing rights and limitations under the License.
*
*  ========================================================================
*
* Description:  Routines for creation of CP/M-86 and FlexOS files.
*
****************************************************************************/


#include <string.h>
#include "linkstd.h"
#include <execpm.h>
#include "pcobj.h"
#include "newmem.h"
#include "reloc.h"
#include "virtmem.h"
#include "fileio.h"
#include "overlays.h"
#include "loadfile.h"
#include "objcalc.h"
#include "ring.h"
#include "dbgall.h"
#include "loadcpm.h"


#ifdef _CPM

void FiniCPM86LoadFile( void )
/***************************
 * terminate writing of load file
 */
{
    group_entry         *group;
    group_entry         *next_group;
    unsigned_32         file_offset;
    unsigned_32         fixup_offset;
    unsigned_16         group_max_size;
    unsigned            group_num;
    cpm86_header        cmd_header;
    SECTION             *sect;

    memset( &cmd_header, 0, sizeof( cpm86_header ) );

    file_offset = 0x8;
    group_num = 0;

    // TODO: tiny - make only 1 group
    // TODO: small/compact - make 2 groups
    // TODO: flexos - create separate stack and fixup groups
    for( group = Groups; group != NULL; group = group->next_group ) {
        if( (group->segflags & SEG_DATA) != 0 ) {
            cmd_header.descriptors[group_num].type = CMD86_GROUP_TYPE_DATA;
            group_max_size = 0x0FFF; // TODO: more for compact/large model?
        } else if( FmtData.u.cpm.shared ) {
            cmd_header.descriptors[group_num].type = CMD86_GROUP_TYPE_PURECODE;
            group_max_size = 0;
        } else {
            cmd_header.descriptors[group_num].type = CMD86_GROUP_TYPE_CODE;
            group_max_size = 0;
        }

        _HostU16toTarg( __ROUND_UP_SIZE_PARA( group->size ), cmd_header.descriptors[group_num].size );
        _HostU16toTarg( __ROUND_UP_SIZE_PARA( group->totalsize ), cmd_header.descriptors[group_num].min );
        _HostU16toTarg( group_max_size, cmd_header.descriptors[group_num].max );
        file_offset += cmd_header.descriptors[group_num].size;
        group_num++;
    }

    if( (FmtData.u.cpm.flags & CPM_FLAG_REL) != 0 ) {
        fixup_offset = __ROUND_UP_SIZE( file_offset, 7);
        _HostU16toTarg( fixup_offset >> 3, cmd_header.fixup_index );
    }

    cmd_header.flags = FmtData.u.cpm.flags;

    WriteLoad( &cmd_header, sizeof( cpm86_header ) );
    DEBUG(( DBG_BASE, "Writing CP/M-86 data" ));

    SeekLoad( sizeof( cpm86_header ) );
    // TODO: write GSRTL
    // TODO: write FASTLOAD group
    for( group = Groups; group != NULL; group = group->next_group ) {
        WriteGroupLoad( group, false );
        NullAlign( 0x10 );          // paragraph alignment.
    }

    SeekLoad( fixup_offset << 4 );

    for( group = Groups; group != NULL; group = next_group ) {
        next_group = group->next_group;
        sect = group->section;
        CurrSect = sect;
        if( ( next_group == NULL ) || ( sect != next_group->section ) ) {
            if( sect->relocs != 0 ) {
                DumpRelocList( sect->reloclist );
            }
        }
    }
}

#endif

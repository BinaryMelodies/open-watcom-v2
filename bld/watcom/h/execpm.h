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
* Description:  CP/M-86 and FlexOS format structures and constants
*
****************************************************************************/


#ifndef _EXECPM_H
#define _EXECPM_H

/* CP/M-86 and FlexOS file header and various tables */
/* ================================================= */

#define CMD86_GROUP_TYPE_END      0x00
#define CMD86_GROUP_TYPE_CODE     0x01
#define CMD86_GROUP_TYPE_DATA     0x02
#define CMD86_GROUP_TYPE_EXTRA    0x03 /* CP/M-86 only */
#define CMD86_GROUP_TYPE_STACK    0x04
#define CMD86_GROUP_TYPE_AUX1     0x05 /* CP/M-86 only */
#define CMD86_GROUP_TYPE_AUX2     0x06 /* CP/M-86 only */
#define CMD86_GROUP_TYPE_AUX3     0x07 /* CP/M-86 only */
#define CMD86_GROUP_TYPE_AUX4     0x08 /* CP/M-86 only */
#define CMD86_GROUP_TYPE_FIXUP    0x08 /* FlexOS only */
#define CMD86_GROUP_TYPE_PURECODE 0x09
#define CMD86_GROUP_TYPE_FASTLOAD 0xFE /* FlexOS only */
#define CMD86_GROUP_TYPE_SRTL     0xFF /* FlexOS only */

#include "pushpck1.h"
typedef struct cpm86_group_descriptor {
    unsigned_8              type;
    unsigned_16             size;
    unsigned_16             base;
    unsigned_16             min;
    unsigned_16             max;
} cpm86_group_descriptor;

typedef struct cpm86_srtlid {
    char                    srtl_name[8];
    unsigned_16             major_version;
    unsigned_16             minor_version;
    unsigned_32             flags;
} cpm86_srtlid;

typedef struct cpm86_header {
    cpm86_group_descriptor  descriptors[8];
    cpm86_group_descriptor  srtl_descriptor;
    cpm86_group_descriptor  fastload_descriptor;
    char                    reserved1[6];
    cpm86_srtlid            srtlid;
    char                    reserved2[10];
    unsigned_8              mpm_flags;
    unsigned_16             rsx_index;
    unsigned_16             fixup_index;
    unsigned_8              flags;
} cpm86_header;
#include "poppck.h"

#endif

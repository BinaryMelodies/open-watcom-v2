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
* Description:  Processing of linker options for CP/M-86 and FlexOS formats.
*
****************************************************************************/

#include <string.h>
#include <ctype.h>
#include "walloca.h"
#include "linkstd.h"
#include "cmdutils.h"
#include "cmdcmd.h"
//#include "execmd.h"
#include "loadcmd.h"
#include "objfree.h"
#include "cmdline.h"
#include "fileio.h"
#include "impexp.h"
#include "objpass1.h"
#include "cmdall.h"

//#ifdef _CPM86

void SetCPM86Fmt( void )
/***********************
 * set up the structures needed to be able to process something in CP/M-86 mode.
 */
{
    if( LinkState & LS_FMT_INITIALIZED )
        return;
    LinkState |= LS_FMT_INITIALIZED;
    FmtData.def_ext = E_CMD;
    FmtData.u.cmd.model = CMD_SMALL;
    FmtData.u.cmd.flags = 0;
    FmtData.u.cmd.mpm_flags = 0;
    FmtData.u.cmd.shared = false;
    FmtData.u.cmd.srl = false;
    FmtData.u.cmd.flexos = false;
    FmtData.u.cmd.fastload = false;
    FmtData.description = NULL;
//    ChkBase( _64K );
}

void FreeCPM86Fmt( void )
/***********************/
{
    _LnkFree( FmtData.description );
//    FreeImpNameTab();
//    FreeExportList();
//    FreeSegFlags( (xxx_seg_flags *)FmtData.u.os2fam.seg_flags );
}

static bool ProcTiny( void )
/**************************/
{
    FmtData.u.cmd.model = CMD_8080;
    return( true );
}

static bool ProcSmall( void )
/***************************/
{
    FmtData.u.cmd.model = CMD_SMALL;
    return( true );
}

static bool ProcCompact( void )
/*****************************/
{
    FmtData.u.cmd.model = CMD_COMPACT;
    return( true );
}

static parse_entry  CpmFormats[] = {
    "8080",         ProcTiny,           MK_CMD,                 0,
    "Tiny",         ProcTiny,           MK_CMD,                 0,
    "Small",        ProcSmall,          MK_CMD,                 0,
    "Compact",      ProcCompact,        MK_CMD,                 0,
    NULL,
};

static bool ProcRSX( void )
/*************************/
{
    FmtData.def_ext = E_RSX;
    FmtData.u.cmd.flags |= CMD_FLAG_RSX;
    return( true );
}

static bool ProcRelocatable( void )
/*********************************/
{
    FmtData.u.cmd.flags |= CMD_FLAG_REL;
    return( true );
}

static bool ProcShared( void )
/****************************/
{
    FmtData.u.cmd.shared = true;
    return( true );
}

static bool ProcNoBanked( void )
/******************************/
{
    FmtData.u.cmd.flags |= CMD_FLAG_NOBANK;
    return( true );
}

static bool Proc8087( void )
/******************************/
{
    FmtData.u.cmd.flags |= CMD_FLAG_8087;
    return( true );
}

static bool Proc8087Optional( void )
/**********************************/
{
    FmtData.u.cmd.flags |= CMD_FLAG_8087OPT;
    return( true );
}

static bool ProcSuspend( void )
/*****************************/
{
    FmtData.u.cmd.flags |= CMD_FLAG_SUSPEND;
    return( true );
}

static bool ProcMPMLock( void )
/*****************************/
{
    FmtData.u.cmd.flags |= CMD_FLAG_MPMLOCK;
    return( true );
}

static bool ProcF1( void )
/************************/
{
    FmtData.u.cmd.mpm_flags |= 0x01;
    return( true );
}

static bool ProcF2( void )
/************************/
{
    FmtData.u.cmd.mpm_flags |= 0x02;
    return( true );
}

static bool ProcF3( void )
/************************/
{
    FmtData.u.cmd.mpm_flags |= 0x04;
    return( true );
}

static bool ProcF4( void )
/************************/
{
    FmtData.u.cmd.mpm_flags |= 0x08;
    return( true );
}

static parse_entry  CpmOptions[] = {
    "RSX",          ProcRSX,            MK_CMD,                 0,
    "RELocatable",  ProcRelocatable,    MK_CMD,                 0,
    "SHARED",       ProcShared,         MK_CMD,                 0,
    "NOBANKed",     ProcNoBanked,       MK_CMD,                 0,
    "8087",         Proc8087,           MK_CMD,                 0,
    "8087OPTional", Proc8087Optional,   MK_CMD,                 0,
    "SUSPend",      ProcSuspend,        MK_CMD,                 0,
    "MPMLock",      ProcMPMLock,        MK_CMD,                 0,
    "F1",           ProcF1,             MK_CMD,                 0,
    "F2",           ProcF2,             MK_CMD,                 0,
    "F3",           ProcF3,             MK_CMD,                 0,
    "F4",           ProcF4,             MK_CMD,                 0,
    NULL,
};

bool ProcCpm86Format( void )
/**************************/
{
    FmtData.def_ext = E_CMD;
    ProcOne( CpmFormats, SEP_NO );
    while( ProcOne( CpmOptions, SEP_NO ) ) {
    }
    return( true );
}

static bool ProcSRL( void )
/*************************/
{
    FmtData.def_ext = E_SRL;
    FmtData.u.cmd.srl = true;
    return( true );
}

static bool ProcFastLoad( void )
/******************************/
{
    FmtData.def_ext = E_SRL;
    FmtData.u.cmd.fastload = true;
    return( true );
}

static parse_entry  FlexOS286Options[] = {
    "SRL",          ProcSRL,            MK_CMD,                 0,
    "FASTLOAD",     ProcFastLoad,       MK_CMD,                 0,
    "POSTLINK",     ProcFastLoad,       MK_CMD,                 0,
    NULL,
};

static bool Proc186( void )
/*************************/
{
    FmtData.def_ext = E_186;
    FmtData.u.cmd.flexos = true;
    return( true );
}

static bool Proc286( void )
/*************************/
{
    FmtData.def_ext = E_286;
    FmtData.u.cmd.flexos = true;
    while( ProcOne( FlexOS286Options, SEP_NO ) ) {
    }
    return( true );
}

static bool Proc386( void )
/*************************/
{
    FmtData.def_ext = E_386;
    return( true );
}

static parse_entry  FlexOSFormats[] = {
    "186",          Proc186,            MK_CMD,                 0,
    "286",          Proc286,            MK_CMD,                 0,
    "386",          Proc386,            MK_COFF,                0,
    NULL
};

bool ProcFlexOSFormat( void )
/***************************/
{
    FmtData.def_ext = E_286;
    ProcOne( FlexOSFormats, SEP_NO );
    return( true );
}

//#endif

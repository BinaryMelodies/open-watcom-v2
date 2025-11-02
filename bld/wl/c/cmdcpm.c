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
#include "cmdcpm.h"
//#include "execpm.h"
#include "loadcpm.h"
#include "objfree.h"
#include "cmdline.h"
#include "fileio.h"
#include "impexp.h"
#include "objpass1.h"
#include "cmdall.h"

#ifdef _CPM

void SetCPM80Fmt( void )
/***********************
 * set up the structures needed to be able to process something in CP/M-80 mode.
 */
{
    if( LinkState & LS_FMT_INITIALIZED )
        return;
    LinkState |= LS_FMT_INITIALIZED;
    FmtData.def_ext = E_COM;
    // TODO
}

void SetCPMPlusFmt( void )
/***********************
 * set up the structures needed to be able to process something in CP/M-80 mode.
 */
{
    if( LinkState & LS_FMT_INITIALIZED )
        return;
    LinkState |= LS_FMT_INITIALIZED;
    FmtData.def_ext = E_COM;
    // TODO
}

void SetPRLFmt( void )
/***********************
 * set up the structures needed to be able to process something in CP/M-80 mode.
 */
{
    if( LinkState & LS_FMT_INITIALIZED )
        return;
    LinkState |= LS_FMT_INITIALIZED;
    FmtData.def_ext = E_PRL;
    // TODO
}

void SetCPM86Fmt( void )
/***********************
 * set up the structures needed to be able to process something in CP/M-86 mode.
 */
{
    if( LinkState & LS_FMT_INITIALIZED )
        return;
    LinkState |= LS_FMT_INITIALIZED;
    FmtData.def_ext = E_CMD;
    FmtData.u.cpm.model = CPM_SMALL;
    FmtData.u.cpm.flags = 0;
    FmtData.u.cpm.mpm_flags = 0;
    FmtData.u.cpm.shared = false;
    FmtData.u.cpm.srl = false;
    FmtData.u.cpm.flexos = false;
    FmtData.u.cpm.fastload = false;
    FmtData.description = NULL;
//    ChkBase( _64K );
}

void FreeCPM80Fmt( void )
/***********************/
{
    _LnkFree( FmtData.description );
    // TODO
//    FreeImpNameTab();
//    FreeExportList();
//    FreeSegFlags( (xxx_seg_flags *)FmtData.u.os2fam.seg_flags );
}

void FreeCPMPlusFmt( void )
/***********************/
{
    _LnkFree( FmtData.description );
    // TODO
//    FreeImpNameTab();
//    FreeExportList();
//    FreeSegFlags( (xxx_seg_flags *)FmtData.u.os2fam.seg_flags );
}

void FreePRLFmt( void )
/***********************/
{
    _LnkFree( FmtData.description );
    // TODO
//    FreeImpNameTab();
//    FreeExportList();
//    FreeSegFlags( (xxx_seg_flags *)FmtData.u.os2fam.seg_flags );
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
    FmtData.u.cpm.model = CPM_8080;
    return( true );
}

static bool ProcSmall( void )
/***************************/
{
    FmtData.u.cpm.model = CPM_SMALL;
    return( true );
}

static bool ProcCompact( void )
/*****************************/
{
    FmtData.u.cpm.model = CPM_COMPACT;
    return( true );
}

static bool ProcCOM( void )
/*************************/
{
    FmtData.def_ext = E_COM;
    return( true );
}

static bool ProcPlus( void )
/*************************/
{
    FmtData.def_ext = E_COM;
    return( true );
}

static bool ProcPRL( void )
/*************************/
{
    FmtData.def_ext = E_PRL;
    return( true );
}

static bool ProcSPR( void )
/*************************/
{
    FmtData.def_ext = E_SPR;
    return( true );
}

static bool ProcBRS( void )
/*************************/
{
    FmtData.def_ext = E_BRS;
    return( true );
}

static bool ProcRSP( void )
/*************************/
{
    FmtData.def_ext = E_RSP;
    return( true );
}

static bool ProcCMD( void )
/*************************/
{
    return( true );
}

static bool ProcRSM( void )
/*************************/
{
    FmtData.def_ext = E_RSM;
    // TODO
    return( true );
}

static bool ProcRSX( void )
/*************************/
{
    FmtData.def_ext = E_RSX;
    // TODO: only for CMD format
    FmtData.u.cpm.flags |= CPM_FLAG_RSX;
    return( true );
}

static bool ProcRelocatable( void )
/*********************************/
{
    FmtData.u.cpm.flags |= CPM_FLAG_REL;
    return( true );
}

static bool ProcShared( void )
/****************************/
{
    FmtData.u.cpm.shared = true;
    return( true );
}

static bool ProcNoBanked( void )
/******************************/
{
    FmtData.u.cpm.flags |= CPM_FLAG_NOBANK;
    return( true );
}

static bool Proc8087( void )
/******************************/
{
    FmtData.u.cpm.flags |= CPM_FLAG_8087;
    return( true );
}

static bool Proc8087Optional( void )
/**********************************/
{
    FmtData.u.cpm.flags |= CPM_FLAG_8087OPT;
    return( true );
}

static bool ProcSuspend( void )
/*****************************/
{
    FmtData.u.cpm.flags |= CPM_FLAG_SUSPEND;
    return( true );
}

static bool ProcMPMLock( void )
/*****************************/
{
    FmtData.u.cpm.flags |= CPM_FLAG_MPMLOCK;
    return( true );
}

static bool ProcF1( void )
/************************/
{
    FmtData.u.cpm.mpm_flags |= 0x01;
    return( true );
}

static bool ProcF2( void )
/************************/
{
    FmtData.u.cpm.mpm_flags |= 0x02;
    return( true );
}

static bool ProcF3( void )
/************************/
{
    FmtData.u.cpm.mpm_flags |= 0x04;
    return( true );
}

static bool ProcF4( void )
/************************/
{
    FmtData.u.cpm.mpm_flags |= 0x08;
    return( true );
}

static parse_entry  CPMModels[] = {
    "8080",         ProcTiny,           MK_CPM,                 0,
    "8086",         ProcSmall,          MK_CPM_16,              0,
    "Tiny",         ProcTiny,           MK_CPM_16,              0,
    "Small",        ProcSmall,          MK_CPM_16,              0,
    "Compact",      ProcCompact,        MK_CPM_16,              0,
    NULL,
};

static parse_entry  CPMOptions[] = {
    "COM",          ProcCOM,            MK_CPM_8 | MK_CPM_PLUS, 0,
    "PLUS",         ProcPlus,           MK_CPM_PLUS,            0,
    "PRL",          ProcPRL,            MK_PRL,                 0,
    "SPR",          ProcSPR,            MK_PRL,                 0,
    "BRS",          ProcBRS,            MK_PRL,                 0,
    "RSP",          ProcRSP,            MK_PRL | MK_CPM_16,     0,
    "CMD",          ProcCMD,            MK_CPM_16,              0,
    "RSM",          ProcRSM,            MK_PRL,                 0,
    "RSX",          ProcRSX,            MK_PRL | MK_CPM_16,     0,
    "RELocatable",  ProcRelocatable,    MK_CPM_16,              0,
    "SHARED",       ProcShared,         MK_CPM_16,              0,
    "NOBANKed",     ProcNoBanked,       MK_CPM_16,              0,
    "8087",         Proc8087,           MK_CPM_16,              0,
    "8087OPTional", Proc8087Optional,   MK_CPM_16,              0,
    "SUSPend",      ProcSuspend,        MK_CPM_16,              0,
    "MPMLock",      ProcMPMLock,        MK_CPM_16,              0,
    "F1",           ProcF1,             MK_CPM_16,              0,
    "F2",           ProcF2,             MK_CPM_16,              0,
    "F3",           ProcF3,             MK_CPM_16,              0,
    "F4",           ProcF4,             MK_CPM_16,              0,
    NULL,
};

bool ProcCPMFormat( void )
/**************************/
{
    ProcOne( CPMModels, SEP_NO );
    while( ProcOne( CPMOptions, SEP_NO ) ) {
    }
    return( true );
}

static bool ProcSRL( void )
/*************************/
{
    FmtData.def_ext = E_SRL;
    FmtData.u.cpm.srl = true;
    return( true );
}

static bool ProcFastLoad( void )
/******************************/
{
    FmtData.def_ext = E_SRL;
    FmtData.u.cpm.fastload = true;
    return( true );
}

static parse_entry  FlexOSModels[] = {
    "Tiny",         ProcTiny,           MK_CPM_16,              0,
    "Small",        ProcSmall,          MK_CPM_16,              0,
    "Compact",      ProcCompact,        MK_CPM_16,              0,
    NULL,
};

static parse_entry  FlexOS286Options[] = {
    "SRL",          ProcSRL,            MK_CPM_16,              0,
    "FASTLOAD",     ProcFastLoad,       MK_CPM_16,              0,
    "POSTLINK",     ProcFastLoad,       MK_CPM_16,              0,
    NULL,
};

static bool Proc186( void )
/*************************/
{
    FmtData.def_ext = E_186;
    FmtData.u.cpm.flexos = true;
    return( true );
}

static bool Proc286( void )
/*************************/
{
    FmtData.def_ext = E_286;
    FmtData.u.cpm.flexos = true;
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
    "186",          Proc186,            MK_CPM_16,              0,
    "286",          Proc286,            MK_CPM_16,              0,
    "386",          Proc386,            MK_COFF,                0,
    NULL
};

bool ProcFlexOSFormat( void )
/***************************/
{
    FmtData.def_ext = E_286;
    ProcOne( FlexOSModels, SEP_NO );
    ProcOne( FlexOSFormats, SEP_NO );
    return( true );
}

#endif

/****************************************************************************************/
/*  JWOBJECT.H                                                                          */
/*                                                                                      */
/*  Author:                                                                             */
/*  Description:                                                                        */
/*                                                                                      */
/*  The contents of this file are subject to the Jet3D Public License                   */
/*  Version 1.02 (the "License"); you may not use this file except in                   */
/*  compliance with the License. You may obtain a copy of the License at                */
/*  http://www.jet3d.com                                                                */
/*                                                                                      */
/*  Software distributed under the License is distributed on an "AS IS"                 */
/*  basis, WITHOUT WARRANTY OF ANY KIND, either express or implied.  See                */
/*  the License for the specific language governing rights and limitations              */
/*  under the License.                                                                  */
/*                                                                                      */
/*  The Original Code is Jet3D, released December 12, 1999.                             */
/*  Copyright (C) 1996-1999 Eclipse Entertainment, L.L.C. All Rights Reserved           */
/*                                                                                      */
/****************************************************************************************/
#pragma once

// Any World Object, Brush, Entity, Actor, etc.

#ifndef OBJECT_H
#define OBJECT_H

#ifdef __cplusplus
//extern "C" {
#endif

#include "BaseType.h"
#include "XForm3d.h"
#include "ExtBox.h"
#include "Defs.h"
#include "vfile.h"
#include "jeProperty.h"
#include "Ortho.h"
#include "object.h"


typedef struct tagGroup Group ;

typedef struct tagObject Object ;

typedef struct tagFindInfo
{
	const Ortho *	pOrtho ;
	const Point	*	pViewPt ;
	Object		*	pObject ;
	float			fMinDistance ;
	int32_t			nFace ;
	int32_t			nFaceEdge ;
	MODE			eMode ;
	OBJECT_KIND		eSelKind ;
} FindInfo ;

#define BRUSH_REATTACH_GOOD	((uint32_t)(-1))
enum {
	OBJECT_NAME_FIELD = 1,
	OBJECT_POSITION_FIELD, 
	OBJECT_POSITION_FIELDX,
	OBJECT_POSITION_FIELDY,
	OBJECT_POSITION_FIELDZ,
	OBJECT_POSITION_FIELD_END
};

typedef jeBoolean (*ObjectListCB)( Object *pObject, void * pVoid ) ;

void		Object_Free( Object ** ppObject ) ;
Object *	Object_Copy( Object * pObject, const int32_t nNumber ) ;
void		Object_AddRef( Object * pObject );
char	*	Object_CreateDefaultName( OBJECT_KIND ObjectKind, int32_t SubKind );
char	*	Object_CreateKindName(  Object * pObject );

// ACCESSORS
// Returns FALSE if object is wrong type.
OBJECT_KIND		Object_GetKind( const Object * pObject );
const char *	Object_GetName( const Object * pObject ) ;
int32_t			Object_GetNameTag( const Object * pObject  );
char		*	Object_GetNameAndTag( const Object * pObject ) ; //Allocates name
jeBoolean		Object_GetTransform( Object * pObject, jeXForm3d * pXForm );
jeBoolean		Object_GetWorldAxialBounds( Object * pObject, jeExtBox *ObjectBounds );
jeBoolean		Object_GetWorldDrawBounds( Object * pObject, jeExtBox *ObjectBounds );
uint32_t			Object_GetMiscFlags( const Object * pObject );
Group		*   Object_GetGroup( const Object * pObject );
uint32_t			Object_GetGroupTag( const Object * pObject );
jeBoolean		Object_IsInLevel( const Object * pObject );
jeBoolean		Object_SelectClosest(  Object * pObject, FindInfo	*	pFindInfo );
int32_t			Object_GetXFormModFlags( Object * pObject );
jeObject	*	Object_GetjeObject( Object * pObject );

// MODIFY
void			Object_ClearMiscFlags( Object * pObject, uint32_t nMiscFlags );
void			Object_SetMiscFlags( Object * pObject, uint32_t nMiscFlags );
jeBoolean		Object_Move(  Object * pObject, const jeVec3d * pWorldDistance );
jeBoolean		Object_Rotate( Object * pObject, ORTHO_AXIS RAxis, float RadianAngle, const jeVec3d * pRotationCenter ) ;
jeBoolean		Object_Size( Object * pObject, const jeExtBox * pSelectedBounds, const float hScale, const float vScale, SELECT_HANDLE eSizeType, ORTHO_AXIS HAxis, ORTHO_AXIS VAxis ) ;
jeBoolean		Object_SetTransform( Object *pObject, jeXForm3d * pXForm );
jeBoolean		Object_SetName( Object * pObject, const char * Name, int32_t nNumber );
void			Object_Shear( Object * pObject, const jeVec3d * pWorldDistance, SELECT_HANDLE eSizeType, ORTHO_AXIS HAxis, ORTHO_AXIS VAxis, const jeExtBox * pSelectedBounds);
void			Object_SetGroupTag( Object * pObject, uint32_t Tag  );
void			Object_SetGroup( Object * pObject, Group * pGroup );
jeProperty_List * Object_BuildDescriptor( Object * pObject );
void			Object_SetProperty( Object * pObject, int DataId, int DataType, jeProperty_Data * pData, jeBoolean bLightUpdate, jeBoolean bBrushUpdate, jeBoolean bBrushLighting  );
void			Object_Update( Object *pObject, int Update_Type, jeBoolean bOverideDirty );
void			Object_Dirty( Object *pObject );
void			Object_SetInLevel( Object *pObject, jeBoolean bInLevel );
jeBoolean		Object_SendMessage( Object *pObect, int32_t message, void * data );

// CAN/IS
jeBoolean		Object_IsInRect( const Object * pObject, jeExtBox *pSelRect, jeBoolean bSelEncompeses );
Group		*	Object_IsMemberOfLockedGroup( const Object * pObject );

//FILE

jeBoolean		Object_WriteToFile( Object * pObject, jeVFile * pF );
jeBoolean		Object_InitFromFile( jeVFile * pF , Object * pObject );
#ifdef __cplusplus
//}
#endif

#endif // Prevent multiple inclusion
/* EOF: Object.h */

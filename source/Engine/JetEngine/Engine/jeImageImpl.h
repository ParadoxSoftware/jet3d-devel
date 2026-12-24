/*!
	@file jeImageImpl.h 
	
	@author Anthony Rufrano (paradoxnj)
	@brief Replacement for jeBitmap using FreeImage

	@par Licence
	The contents of this file are subject to the Jet3D Public License       
	Version 1.02 (the "License"); you may not use this file except in         
	compliance with the License. You may obtain a copy of the License at       
	http://www.jet3d.com                                                        
                                                                             
	@par
	Software distributed under the License is distributed on an "AS IS"           
	basis, WITHOUT WARRANTY OF ANY KIND, either express or implied.  See           
	the License for the specific language governing rights and limitations          
	under the License.                                                               
                                                                                  
	@par
	The Original Code is Jet3D, released December 12, 1999.                            
	Copyright (C) 1996-1999 Eclipse Entertainment, L.L.C. All Rights Reserved           
*/
#ifndef __JE_IMAGE_IMPL_H__
#define __JE_IMAGE_IMPL_H__

#include "jeImage.h"

/*class jeImageImpl : public jeImage
{
public:
	jeImageImpl();
	virtual ~jeImageImpl();

protected:
	uint32_t m_iRefCount;
	jeTexture *m_pTexture;

	uint8_t *m_pData;
	int32_t m_Width;
	int32_t m_Height;
	int32_t m_ByteDepth;
	int32_t m_ImageSize;

	std::string m_strFileName;
	std::string m_strType;

public:
	uint32_t AddRef();
	uint32_t Release();

	const std::string &getType() { return m_strType; }
	const std::string &getName() { return m_strFileName; }

	bool isDirty();
	bool isLoaded();

	jeBoolean Create(int32_t Width, int32_t Height, int32_t BPP);
	void Destroy();

	const int32_t GetWidth() const;
	const int32_t GetHeight() const;
	const int32_t GetBPP() const;
	const int32_t GetImageSize() const;
	
	void SetBits(uint8_t *pBits);
	uint8_t * GetBits();
	
	void SetTextureHandle(jeTexture *Texture);
	jeTexture * GetTextureHandle();
};

class jeImage_BMP : public jet3d::jeResourceFactory
{
public:
	jeImage_BMP() { m_strFileExtension = "bmp"; }
	virtual ~jeImage_BMP() {}

protected:
	typedef struct _BitmapFileHeader
	{
		uint16_t bfType;
		uint32_t bfSize;
		uint16_t bfReserved1;
		uint16_t bfReserved2;
		uint32_t bfOffBits;
	} BitmapFileHeader;

	typedef struct _BitmapInfoHeader
	{
		uint32_t biSize;
		int32_t biWidth;
		int32_t biHeight;
		uint16_t biPlanes;
		uint16_t biBitCount;
		uint32_t biCompression;
		uint32_t biSizeImage;
		int32_t biXPelsPerMeter;
		int32_t biYPelsPerMeter;
		uint32_t biClrUsed;
		uint32_t biClrImportant;
	} BitmapInfoHeader;

	std::string m_strFileExtension;

public:
	jet3d::jeResource *Load(jeVFile *pFile);
	jeBoolean Save(jeVFile *pFile, jet3d::jeResource *pResource);

	const std::string &GetFileExtension() { return m_strFileExtension; }
};
*/
#endif
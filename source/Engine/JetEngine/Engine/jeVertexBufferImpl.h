/*!
	@file jeVertexBufferImpl.h
	@author Anthony Rufrano (paradoxnj)
	@brief The vertex buffer implementation
*/
#ifndef JE_VERTEXBUFFER_IMPL_H
#define JE_VERTEXBUFFER_IMPL_H

#include <vector>
#include "jeVertexBuffer.h"

class jeVertexBufferImpl : public jeVertexBuffer
{
public:
	jeVertexBufferImpl();
	virtual ~jeVertexBufferImpl();

private:
	std::vector<jeTLVertex>					m_Buffer;
	jeMaterial								*m_pMaterial;
	uint32_t									m_RefCount;

public:
	uint32_t									AddRef();
	uint32_t									Release();

	int16_t									AddVertices(jeTLVertex *Pnts, int32_t NumPoints);
	jeBoolean								SetMaterial(jeMaterial *Material);
	void									ClearBuffer();
};

#endif

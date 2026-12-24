/*
	@file jeSingleton.h
	@author Anthony Rufrano (paradoxnj)
	@brief Templated singleton class

	The contents of this file are subject to the Jet3D Public License
	Version 1.02 (the "License"); you may not use this file except in
	compliance with the License. You may obtain a copy of the License at
	http://www.jet3d.com

	Software distributed under the License is distributed on an "AS IS"
	basis, WITHOUT WARRANTY OF ANY KIND, either express or implied.  See
	the License for the specific language governing rights and limitations
	under the License.

	The Original Code is Jet3D, released December 12, 1999.
	Copyright (C) 1996-1999 Eclipse Entertainment, L.L.C. All Rights Reserved
*/
#ifndef __JE_SINGLETON_H__
#define __JE_SINGLETON_H__

namespace jet3d {

template <typename T> class Singleton
{
protected:
	static T* s_Singleton;

public:
	Singleton() noexcept
	{
		s_Singleton = static_cast<T*>(this);
	}

	Singleton(const Singleton<T>&) = delete;
	Singleton(Singleton<T>&&) = delete;
	Singleton& operator=(const Singleton<T>&) = delete;
	Singleton& operator=(Singleton<T>&&) = delete;
	virtual ~Singleton()
	{
		assert(s_Singleton);
		s_Singleton = nullptr;
	}

	static T& getSingleton()
	{
		assert(s_Singleton);
		return *s_Singleton;
	}

	static T* getSingletonPtr()
	{
		return s_Singleton;
	}
};

template <typename T> T* Singleton<T>::s_Singleton = nullptr;

} // namespace Jet3D

#endif

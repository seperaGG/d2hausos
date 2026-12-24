#ifndef D2RE_FOG_STORMTPL_H
#define D2RE_FOG_STORMTPL_H

#include <windows.h>
#include <stddef.h>
#include "Storm.h"

#define STORMLINE_TYPE		(-2)
#define LINK_AFTER			1
#define LINK_BEFORE			2
#define SMEM_ZERO			8

class type_info
{
public:
	virtual ~type_info();
	const char *raw_name() const;
private:
	void		*_m_data;
	char		_m_d_name[1];
};

#define STORM_TYPENAME(T)	(((const char *)&typeid(T)) + 8)
#define STORM_ALLOC(nSize, pszType, dwFlags)	SMemAlloc(nSize, pszType, STORMLINE_TYPE, dwFlags)
#define STORM_FREE(p, pszType)	SMemFree(p, pszType, STORMLINE_TYPE, 0)

inline void *__cdecl operator new(size_t nBytes, void *pMemory)
{
	return pMemory;
}

template <class T> class TSGetLink;
template <class T, class TGetLink> struct TSList;

template <class T> class TSLink
{
	friend struct TSList<T, TSGetLink<T> >;

public:
	TSLink<T>	*m_prevlink;
	T			*m_next;

	TSLink()
	{
		m_prevlink = NULL;
		m_next = NULL;
	}
	~TSLink()
	{
		Unlink();
	}
	T *Next() const
	{
		return ((INT_PTR)m_next > 0) ? m_next : NULL;
	}
private:
	TSLink<T> *NextLink(int nLinkOffset) const
	{
		if ((INT_PTR)m_next < 0)
			return (TSLink<T> *)~(INT_PTR)m_next;
		if (nLinkOffset < 0)
			nLinkOffset = (int)((BYTE *)this - (BYTE *)m_prevlink->m_next);
		return (TSLink<T> *)((BYTE *)m_next + nLinkOffset);
	}
public:
	void Unlink()
	{
		if (m_prevlink)
		{
			NextLink(-1)->m_prevlink = m_prevlink;
			m_prevlink->m_next = m_next;
			m_prevlink = NULL;
			m_next = NULL;
		}
	}
};

template <class T> class TSGetLink
{
public:
	static TSLink<T> *Link(const void *ptElement, const int nLinkOffset)
	{
		return (TSLink<T> *)ptElement;
	}
};

template <class T, class TGetLink = TSGetLink<T> > struct TSList
{
	int			m_linkoffset;
	mutable TSLink<T>	m_terminator;

	TSList()
	{
		m_linkoffset = 0;
		InitializeTerminator();
	}
	~TSList()
	{
		UnlinkAll();
	}
	T *Head()
	{
		return m_terminator.Next();
	}
private:
	TSLink<T> *Link(const T *ptElement) const
	{
		return (ptElement != NULL) ? TGetLink::Link(ptElement, m_linkoffset) : &m_terminator;
	}
public:
	void LinkNode(T *ptElement, int nWhere, T *ptRelative)
	{
		TSLink<T> *ptLink = Link(ptElement);

		if (ptLink->m_prevlink != NULL)
			ptLink->Unlink();
		TSLink<T> *ptRelativeLink;
		if (ptRelative != NULL)
			ptRelativeLink = Link(ptRelative);
		else
			ptRelativeLink = &m_terminator;
		switch (nWhere)
		{
		case LINK_AFTER:
			{
				ptLink->m_prevlink = ptRelativeLink;
				ptLink->m_next = ptRelativeLink->m_next;
				TSLink<T> *ptNextLink = ptRelativeLink->NextLink(m_linkoffset);
				ptNextLink->m_prevlink = ptLink;
				ptRelativeLink->m_next = ptElement;
			}
			break;
		default:
			{
				TSLink<T> *ptPrevLink = ptRelativeLink->m_prevlink;
				ptLink->m_prevlink = ptPrevLink;
				ptLink->m_next = ptPrevLink->m_next;
				ptPrevLink->m_next = ptElement;
				ptRelativeLink->m_prevlink = ptLink;
			}
			break;
		}
	}
	T *NewNode(int nWhere, DWORD dwExtraBytes, DWORD dwFlags)
	{
		T *ptElement;

		ptElement = new (dwExtraBytes, dwFlags) T;
		if (nWhere)
			LinkNode(ptElement, nWhere, NULL);
		return ptElement;
	}
	static void FreeData(T *ptData, const char *pszType) { STORM_FREE(ptData, pszType); }
	void DeleteAll()
	{
		T *ptElement;

		for (;;)
		{
			ptElement = Head();
			if (!ptElement)
				break;
			ptElement->~T();
			FreeData(ptElement, STORM_TYPENAME(T));
		}
	}
	void UnlinkAll()
	{
		T *ptElement;

		while ((ptElement = Head()))
			UnlinkNode(ptElement);
	}
	void UnlinkNode(T *ptElement) { Link(ptElement)->Unlink(); }
private:
	void InitializeTerminator()
	{
		m_terminator.m_prevlink = &m_terminator;
		m_terminator.m_next = (T *)~(INT_PTR)&m_terminator;
	}
};

template <class T> class TSNodeMemory
{
public:
	void *__cdecl operator new(size_t nBytes, size_t nExtraBytes, DWORD dwFlags)
	{
		return STORM_ALLOC(nBytes + nExtraBytes, STORM_TYPENAME(T), dwFlags | SMEM_ZERO);
	}
	void __cdecl operator delete(void *pMemory)
	{
		SMemFree(pMemory, "delete", -1, 0);
	}
	void __cdecl operator delete(void *pMemory, size_t nExtraBytes, DWORD dwFlags)
	{
		STORM_FREE(pMemory, STORM_TYPENAME(T));
	}
};

template <class T> class TSLinkedNode : public TSNodeMemory<T>
{
public:
	TSLink<T>	m_link;

	~TSLinkedNode()
	{
		Unlink();
	}
	T *Next()
	{
		return m_link.Next();
	}
	void Unlink()
	{
		m_link.Unlink();
	}
};

class CCritSect
{
public:
	CRITICAL_SECTION	m_critsect;

	CCritSect() { InitializeCriticalSection(&m_critsect); }
	~CCritSect() { DeleteCriticalSection(&m_critsect); }
	void Enter(BOOL fForWriting) { EnterCriticalSection(&m_critsect); }
	void Leave(BOOL fForWriting) { LeaveCriticalSection(&m_critsect); }
};

#endif

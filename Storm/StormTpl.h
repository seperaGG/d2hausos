#ifndef STORMTPL_H
#define STORMTPL_H

#include <stddef.h>

#define LIST_UNSETOFFSET	((int)0xDDDDDDDD)
#define LINKOFFSET(T, m)	((int)((INT_PTR)&((T *)16)->m - 16))
#define LINK_AFTER			1
#define LINK_BEFORE			2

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
#define STORM_REALLOC(p, nSize, pszType, dwFlags)	SMemReAlloc(p, nSize, pszType, STORMLINE_TYPE, dwFlags)
#define STORM_FREE(p, pszType)	SMemFree(p, pszType, STORMLINE_TYPE, 0)

#define SMEM_INPLACE		16
#define SMEM_ZERO			8
inline void *__cdecl operator new(size_t nBytes, void *pMemory)
{
	return pMemory;
}
inline void __cdecl operator delete(void *pMemory)
{
	if (pMemory)
		SMemFree(pMemory, "delete", -1, 0);
}
inline void *__cdecl operator new(size_t nBytes)
{
	return SMemAlloc(nBytes, "new", -1, 0);
}

#define STORM_ITERATE(T, tList, ptElement)     \
	for (T *ptElement = (tList).Head(), *ptIterateDelete = NULL; (INT_PTR)ptElement > 0; \
		ptIterateDelete \
			? (ptElement = (tList).DeleteElement(ptElement), \
				ptElement = (INT_PTR)ptIterateDelete > 0 ? ptElement : NULL, \
				ptIterateDelete = NULL, \
				ptElement) \
			: ptElement = (tList).LinkNext(ptElement))
#define STORM_ITERATE_DELETE \
	{ \
		++ptIterateDelete; \
		continue; \
	}

template <class T> class TSGetLink;
template <class T> class TSGetExplicitLink;
template <class T, class TGetLink> struct TSList;

template <class T> class TSLink
{
	friend struct TSList<T, TSGetLink<T> >;
	friend struct TSList<T, TSGetExplicitLink<T> >;

public:
	TSLink<T>	*m_prevlink;
	T			*m_next;

	TSLink()
	{
		m_prevlink = NULL;
		m_next = NULL;
	}
	TSLink(const TSLink<T> &tSource)
	{
		m_prevlink = NULL;
		m_next = NULL;
	}
	~TSLink()
	{
		Unlink();
	}
	TSLink<T> &operator=(const TSLink<T> &tSource)
	{
		return *this;
	}
	T *Next() const
	{
		return ((INT_PTR)m_next > 0) ? m_next : NULL;
	}
	T *Prev() const
	{
		return m_prevlink->m_prevlink->Next();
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

template <class T> class TSGetExplicitLink
{
public:
	static TSLink<T> *Link(const void *ptElement, const int nLinkOffset)
	{
		TSLink<T> *ptLink = (TSLink<T> *)((BYTE *)ptElement + nLinkOffset);

		return ptLink;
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

template <class T, class TGetLink> struct TSList
{
	int			m_linkoffset;
	mutable TSLink<T>	m_terminator;

private:
	TSLink<T> *Link(const T *ptElement) const
	{
		return (ptElement != NULL) ? TGetLink::Link(ptElement, m_linkoffset) : &m_terminator;
	}
public:
	TSList()
	{
		m_linkoffset = 0;
		InitializeTerminator();
	}
	void StartAt(int nLinkOffset)
	{
		m_linkoffset = nLinkOffset;
		InitializeTerminator();
	}
	TSList(const TSList<T, TGetLink> &tList)
	{
		m_linkoffset = tList.m_linkoffset;
		InitializeTerminator();
	}
	~TSList()
	{
		UnlinkAll();
	}
	void ChangeLinkOffset(int nLinkOffset)
	{
		if (nLinkOffset == m_linkoffset)
			return;
		UnlinkAll();
		StartAt(nLinkOffset);
	}
	T *Head()
	{
		return m_terminator.Next();
	}
	BOOL IsEmpty() const
	{
		return !m_terminator.Next();
	}
	T *Tail() const
	{
		return m_terminator.Prev();
	}
	T *LinkNext(const T *ptElement)
	{
		return Link(ptElement)->m_next;
	}
	T *Next(const T *ptElement)
	{
		TSLink<T> *ptLink = Link(ptElement);

		return ptLink->Next();
	}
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
	T *DeleteElement(T *ptElement)
	{
		T *ptNext = Next(ptElement);
		ptElement->~T();
		FreeData(ptElement, STORM_TYPENAME(T));
		return ptNext;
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

template <class T, int nExplicitOffset> class TSExplicitList : public TSList<T, TSGetExplicitLink<T> >
{
public:
	TSExplicitList()
	{
		this->StartAt(nExplicitOffset);
	}
};

template <class T> class TSCD
{
public:
	static void Construct(T *ptObject)
	{
		::new (ptObject) T;
	}
	static void CopyConstruct(T *ptObject, const T *ptSource)
	{
		::new (ptObject) T(*ptSource);
	}
	static void Destruct(T *ptObject) { ptObject->~T(); }
};

template <class T> class TSArrayBase
{
public:
	DWORD		m_alloc;
	DWORD		m_count;
	T			*m_data;

	void Constructor() { m_alloc = 0; m_count = 0; m_data = NULL; }
	DWORD Count() const { return m_count; }
	T *Ptr() { return m_data; }
	const T *Ptr() const { return m_data; }
	const T &operator[](DWORD i) const { return m_data[i]; }
	T &operator[](DWORD i) { return m_data[i]; }
	T *Top() { return m_count ? &m_data[m_count - 1] : NULL; }
	static void FreeData(T *ptData, const char *pszType) { STORM_FREE(ptData, pszType); }
};

template <class T, class TCD> class TSFixedArray : public TSArrayBase<T>
{
public:
	TSFixedArray()
	{
	}
	TSFixedArray(const TSFixedArray<T, TCD> &tSource)
	{
		Constructor();
		Set(tSource.m_count, tSource.m_data);
	}
	~TSFixedArray()
	{
		DWORD i;

		for (i = 0; i < m_count; i++)
			TCD::Destruct(&(*this)[i]);
		if (m_data)
			STORM_FREE(Ptr(), STORM_TYPENAME(T));
	}
	TSFixedArray<T, TCD> &operator=(const TSFixedArray<T, TCD> &tSource)
	{
		if (this != &tSource)
			Set(tSource.Count(), tSource.Ptr());
		return *this;
	}
	void Set(DWORD dwCount, const T *ptSource)
	{
		DWORD i;

		SetAllocNoCopy(dwCount);
		for (i = 0; i < dwCount; i++)
			TCD::CopyConstruct(&m_data[i], ptSource++);
		m_count = dwCount;
	}
	void SetAllocNoCopy(DWORD dwAlloc)
	{
		T *ptData = m_data;

		m_alloc = dwAlloc;
		if (ptData || dwAlloc)
			m_data = (T *)STORM_REALLOC(ptData, dwAlloc * sizeof(T), STORM_TYPENAME(T), 0);
	}
	void SetAlloc(DWORD dwAlloc)
	{
		T *ptOldData;
		DWORD dwMove;
		DWORD i;

		ptOldData = m_data;
		for (i = dwAlloc; i < Count(); i++)
			ptOldData[i].~T();
		m_alloc = dwAlloc;
		m_data = (T *)STORM_REALLOC(ptOldData, dwAlloc * sizeof(T), STORM_TYPENAME(T), SMEM_INPLACE);
		if (m_data)
			return;
		m_data = (T *)STORM_ALLOC(dwAlloc * sizeof(T), STORM_TYPENAME(T), 0);
		if (!ptOldData)
			return;
		dwMove = dwAlloc < Count() ? dwAlloc : Count();
		for (i = 0; i < dwMove; i++)
		{
			TCD::CopyConstruct(&m_data[i], &ptOldData[i]);
			ptOldData[i].~T();
		}
		FreeData(ptOldData, STORM_TYPENAME(T));
	}
	void Clear()
	{
		this->~TSFixedArray<T, TCD>();
		Constructor();
	}
};

template <class T, class TCD = TSCD<T> > class TSGrowableArray : public TSFixedArray<T, TCD>
{
public:
	DWORD		m_chunk;

	TSGrowableArray()
	{
		m_alloc = 0;
		m_count = 0;
		m_data = NULL;
		m_chunk = 0;
	}
	void GrowTo(DWORD dwIndex, BOOL bZero)
	{
		DWORD i;

		if (dwIndex < m_count)
			return;
		GrowBy(dwIndex - m_count + 1, TRUE);
		if (bZero)
			SMemZero(&m_data[m_count], (dwIndex - m_count + 1) * sizeof(T));
		for (i = m_count; i <= dwIndex; i++)
			TCD::Construct(&m_data[i]);
		m_count = dwIndex + 1;
	}
	void SetCount(UINT dwCount)
	{
		DWORD i;

		if (dwCount > m_count)
		{
			GrowBy(dwCount - m_count, TRUE);
			for (i = m_count; i < dwCount; i++)
				TCD::Construct(&m_data[i]);
		}
		else if (dwCount < m_count)
		{
			for (i = dwCount; i < m_count; i++)
				TCD::Destruct(&m_data[i]);
		}
		m_count = dwCount;
	}
	void RemoveAll()
	{
		SetCount(0);
	}
	T *AddEmpty()
	{
		GrowBy(1, TRUE);
		TCD::Construct(&m_data[m_count]);
		return &m_data[m_count++];
	}
	DWORD Add(DWORD dwCount, const T *ptSource)
	{
		DWORD i;

		GrowBy(dwCount, TRUE);
		for (i = 0; i < dwCount; i++)
			TCD::CopyConstruct(&m_data[m_count + i], ptSource++);
		m_count += dwCount;
		return m_count - dwCount;
	}
	void GrowBy(DWORD dwCount, BOOL bRound)
	{
		DWORD dwChunk;

		dwCount += m_count;
		if (dwCount > m_alloc)
		{
			if (bRound)
			{
				dwChunk = m_chunk;
				if (!dwChunk)
					dwChunk = ChunkFor(dwCount);
				dwCount = RoundUpTo(dwCount, dwChunk);
			}
			SetAlloc(dwCount);
		}
	}
	DWORD ChunkFor(DWORD dwCount)
	{
		if (dwCount < max(8, 256 / sizeof(T)))
		{
			while (dwCount & (dwCount - 1))
				dwCount &= dwCount - 1;
			if (dwCount < 1)
				return 1;
		}
		else
		{
			m_chunk = max(8, 256 / sizeof(T));
			dwCount = max(8, 256 / sizeof(T));
		}
		return dwCount;
	}
	DWORD RoundUpTo(DWORD dwValue, DWORD dwChunk)
	{
		DWORD dwRest;

		dwRest = dwValue % dwChunk;
		if (dwRest)
			dwValue += dwChunk - dwRest;
		return dwValue;
	}
};

class HASHKEY_NONE
{
public:
	BYTE		unobserved_00;

	BOOL operator==(const HASHKEY_NONE &tKey) const { return TRUE; }
};

template <class T, class K> struct TSHashObject : TSNodeMemory<T>
{
	DWORD		m_hashval;
	TSLink<T>	m_linktoslot;
	TSLink<T>	m_linktofull;
	K			m_key;

	TSHashObject()
	{
	}
	TSHashObject(const TSHashObject<T, K> &tSource)
	{
	}
	TSHashObject<T, K> &operator=(const TSHashObject<T, K> &tSource)
	{
		return *this;
	}
};

template <class T, class K> class TSHashObjectChunk : public TSNodeMemory< TSHashObjectChunk<T, K> >
{
public:
	TSGrowableArray<T>	m_array;
	TSLink< TSHashObjectChunk<T, K> >	m_link;
};

template <class T, class K> struct TSHashTable
{
	TSExplicitList<T, LIST_UNSETOFFSET>	m_fulllist;
	DWORD		m_fullness;
	TSGrowableArray< TSExplicitList<T, LIST_UNSETOFFSET> >	m_slotlistarray;
	DWORD		m_hashmask;

	void SetSlotCount(DWORD dwSlots) { m_slotlistarray.SetCount(dwSlots); }
	TSHashTable()
	{
		int nLinkOffset;

		m_fullness = 0;
		m_fulllist.ChangeLinkOffset(LINKOFFSET(T, m_linktofull));
		m_hashmask = 3;
		SetSlotCount(m_hashmask + 1);
		nLinkOffset = LINKOFFSET(T, m_linktoslot);
		for (DWORD i = 0; i <= m_hashmask; i++)
			m_slotlistarray[i].ChangeLinkOffset(nLinkOffset);
	}
private:
	virtual void InternalDelete(T *ptElement)
	{
		ptElement->~T();
		m_fulllist.FreeData(ptElement, STORM_TYPENAME(T));
	}
	virtual T *InternalNew(TSExplicitList<T, LIST_UNSETOFFSET> *ptList, DWORD dwExtraBytes, DWORD dwFlags)
	{
		return ptList->NewNode(LINK_AFTER, dwExtraBytes, dwFlags);
	}
public:
	virtual ~TSHashTable()
	{
		EmptyLists(TRUE);
	}
	virtual void Destroy()
	{
		EmptyLists(TRUE);
		m_fullness = 0;
		m_hashmask = 0;
		m_slotlistarray.Clear();
	}
	T *New(UINT dwHashVal, const K &tKey, DWORD dwExtraBytes, DWORD dwFlags)
	{
		T *ptElement;
		DWORD dwSlot;

		dwSlot = ComputeSlot(dwHashVal);
		if (CountBucket(dwSlot))
			dwSlot = ComputeSlot(dwHashVal);
		ptElement = InternalNew(&m_slotlistarray[dwSlot], dwExtraBytes, dwFlags);
		m_fulllist.LinkNode(ptElement, LINK_BEFORE, NULL);
		ptElement->m_hashval = dwHashVal;
		ptElement->m_key = tKey;
		return ptElement;
	}
	T *Ptr(UINT dwHashVal, const K &tKey)
	{
		STORM_ITERATE(T, m_slotlistarray[ComputeSlot(dwHashVal)], ptElement)
		{
			if (ptElement->m_hashval == dwHashVal && ptElement->m_key == tKey)
				return ptElement;
		}
		return NULL;
	}
	BOOL CountBucket(DWORD dwSlot)
	{
		if (m_hashmask >= 1023)
			return FALSE;
		if (m_fullness > 3)
			m_fullness -= 3;
		else
			m_fullness = 0;
		STORM_ITERATE(T, m_slotlistarray[dwSlot], ptElement)
		{
			if (++m_fullness > 13)
			{
				m_fullness = 0;
				GrowListArray();
				return TRUE;
			}
		}
		return FALSE;
	}
	DWORD ComputeSlot(DWORD dwHashVal) { return dwHashVal & m_hashmask; }
private:
	void GrowListArray()
	{
		T *ptElement;
		DWORD dwOldSize;
		DWORD dwNewSize;
		DWORD i;
		int nLinkOffset;

		dwOldSize = m_hashmask + 1;
		dwNewSize = 2 * dwOldSize;
		nLinkOffset = LINKOFFSET(T, m_linktoslot);
		TSExplicitList<T, LIST_UNSETOFFSET> tList;
		tList.ChangeLinkOffset(nLinkOffset);
		for (i = 0; i < dwOldSize; i++)
		{
			while ((ptElement = m_slotlistarray[i].Head()) != NULL)
				tList.LinkNode(ptElement, LINK_BEFORE, NULL);
		}
		SetSlotCount(dwNewSize);
		for (i = 0; i < dwNewSize; i++)
		{
			m_slotlistarray[i].ChangeLinkOffset(nLinkOffset);
		}
		m_hashmask = dwNewSize - 1;
		while ((ptElement = tList.Head()) != NULL)
		{
			m_slotlistarray[ComputeSlot(ptElement->m_hashval)].LinkNode(ptElement, LINK_BEFORE, NULL);
		}
	}
public:
	void EmptyLists(BOOL fUnlinkOnly)
	{
		T *ptElement;
		DWORD i;

		m_fullness = 0;
		m_fulllist.UnlinkAll();
		for (i = 0; i < m_slotlistarray.Count(); i++)
		{
			while ((ptElement = m_slotlistarray[i].Head()) != NULL)
			{
				if (fUnlinkOnly)
					m_slotlistarray[i].UnlinkNode(ptElement);
				else
					InternalDelete(ptElement);
			}
		}
	}
	void UnlinkElement(T *ptElement)
	{
		if (ptElement->m_linktoslot.m_next)
		{
			ptElement->m_linktoslot.Unlink();
			ptElement->m_linktofull.Unlink();
		}
	}
	void Delete(T *ptElement)
	{
		UnlinkElement(ptElement);
		InternalDelete(ptElement);
	}
};

template <class T, class K, int N> struct TSHashTableReuse : TSHashTable<T, K>
{
	TSExplicitList<T, LIST_UNSETOFFSET>	m_reuselist;
	DWORD		m_chunksize;
	TSExplicitList<TSHashObjectChunk<T, K>, ((int)&((TSHashObjectChunk<T, K> *)0)->m_link)>	m_chunklist;

	TSHashTableReuse()
	{
		int nLinkOffset;

		m_chunksize = 16;
		nLinkOffset = LINKOFFSET(T, m_linktoslot);
		m_reuselist.ChangeLinkOffset(nLinkOffset);
	}
private:
	virtual void InternalDelete(T *ptElement)
	{
		if (N)
		{
			m_fulllist.UnlinkNode(ptElement);
			m_reuselist.LinkNode(ptElement, LINK_AFTER, NULL);
		}
		else
		{
			ptElement->~T();
			m_fulllist.FreeData(ptElement, STORM_TYPENAME(T));
		}
	}
	void GrowChunk(TSHashObjectChunk<T, K> *ptChunk)
	{
		ptChunk->m_array.GrowBy(m_chunksize, FALSE);
		m_chunksize *= 2;
	}
	virtual T *InternalNew(TSExplicitList<T, LIST_UNSETOFFSET> *ptList, DWORD dwExtraBytes, DWORD dwFlags)
	{
		T *ptElement;
		T *ptNew;
		TSHashObjectChunk<T, K> *ptChunk;

		if (N)
		{
			ptElement = m_reuselist.Head();
			if (!ptElement)
			{
				for (;;)
				{
					ptChunk = m_chunklist.Head();
					if (ptChunk && ptChunk->m_array.m_alloc - ptChunk->m_array.m_count)
						break;
					ptChunk = m_chunklist.NewNode(LINK_AFTER, 0, 0);
					GrowChunk(ptChunk);
				}
				ptNew = ptChunk->m_array.AddEmpty();
				ptElement = ptNew;
			}
			ptList->LinkNode(ptElement, LINK_AFTER, NULL);
		}
		else
		{
			ptElement = ptList->NewNode(LINK_AFTER, dwExtraBytes, dwFlags);
		}
		return ptElement;
	}
public:
	virtual ~TSHashTableReuse()
	{
		FreeReuse();
	}
	virtual void Destroy()
	{
		this->EmptyLists(FALSE);
		FreeReuse();
	}
	void FreeReuse()
	{
		m_chunklist.DeleteAll();
		m_reuselist.DeleteAll();
	}
};

template <class T, class TExport, int N> struct TSExportTableSimple : TSHashTableReuse<T, HASHKEY_NONE, N>
{
	HASHKEY_NONE	m_key;
	DWORD		m_sequence;
	BOOL		m_wrapped;

	TSExportTableSimple()
	{
		m_sequence = ~(DWORD)(INT_PTR)this & 268435455;
		m_wrapped = FALSE;
	}
	DWORD GenerateUniqueHandle()
	{
		for (;;)
		{
			if (!++m_sequence)
			{
				m_wrapped = TRUE;
				continue;
			}
			if (!m_wrapped || !Ptr(m_sequence))
				break;
		}
		return m_sequence;
	}
	T *Ptr(DWORD dwHandle)
	{
		return TSHashTable<T, HASHKEY_NONE>::Ptr(dwHandle, m_key);
	}
	T *New(DWORD *pdwHandle)
	{
		*pdwHandle = GenerateUniqueHandle();
		return TSHashTable<T, HASHKEY_NONE>::New(*pdwHandle, m_key, 0, 0);
	}
	void Delete(T *ptElement)
	{
		TSHashTable<T, HASHKEY_NONE>::Delete(ptElement);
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

template <class T, class TExport, class TLockedExport, class TLock, int N> struct TSExportTableSync
	: TSExportTableSimple<T, TExport, N>
{
	TLock		m_sync;

	TSExportTableSync() { }
	BOOL IsWriteLock(int nLocked) { return nLocked == 1; }
	void SyncEnterLock(int *pnLocked, BOOL fForWriting)
	{
		m_sync.Enter(fForWriting);
		*pnLocked = fForWriting ? 1 : -1;
	}
	void SyncLeaveLock(int nLocked)
	{
		if (nLocked)
			m_sync.Leave(IsWriteLock(nLocked));
	}
	T *Lock(DWORD dwHandle, int *pnLocked, BOOL fForWriting)
	{
		T *ptElement;

		SyncEnterLock(pnLocked, fForWriting);
		ptElement = this->Ptr(dwHandle);
		if (!ptElement)
		{
			SyncLeaveLock(*pnLocked);
			*pnLocked = 0;
		}
		return ptElement;
	}
	T *NewLock(DWORD *pdwHandle, int *pnLocked)
	{
		T *ptElement;

		SyncEnterLock(pnLocked, TRUE);
		ptElement = this->New(pdwHandle);
		return ptElement;
	}
	void Unlock(int nLocked)
	{
		SyncLeaveLock(nLocked);
	}
	void DeleteLocked(T *ptElement, int nLocked)
	{
		TSExportTableSimple<T, TExport, N>::Delete(ptElement);
		SyncLeaveLock(nLocked);
	}
	void Delete(DWORD dwHandle)
	{
		int nLocked;

		DeleteLocked(Lock(dwHandle, &nLocked, TRUE), nLocked);
	}
};

#endif

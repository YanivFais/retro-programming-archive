/*****************************************************************************
 * JHashtable.h: interface&implementation for hash table                     *
 * a code for basic hash table from java "as is"                             *
 * added only operator [] for more STL compatibility                         *
 *****************************************************************************/

#ifndef _JHASHTABLE__H
#define _JHASHTABLE__H

#include <stdlib.h>

template <class KeyType, class ObjType>
class JHashtable
{
public:
	JHashtable( unsigned initialCapacity = 101, float loadFactor = 0.5f );
	virtual ~JHashtable();

	unsigned size() const { return m_count; }
	bool isEmpty() const { return m_count == 0; }
	bool contains( const ObjType& value ) const;
	bool containsKey( const KeyType& key ) const;
	const ObjType& get( const KeyType& key );


	void rehash();
	ObjType put( const KeyType& key, const ObjType& value );
	ObjType remove( const KeyType& key );
	void clear();
	const ObjType& operator [] (KeyType key) { return get(key); }

	//C++ specific user hash function
	void setHashFunction( unsigned(*func)(const KeyType& key) ) 
	{ UserHash = func; }
 
private:
	//type for Entries
	struct JHashtableEntry
	{
		unsigned hash;
		KeyType key;
		ObjType value;
		JHashtableEntry* next;
	};

	//Member variables
	unsigned m_count;	//the size of the elements in the hashtable
	unsigned m_tableSize;	//the size of the table.
	unsigned m_threshold;
	float m_loadFactor;
	JHashtableEntry** m_table;

	
	//Helper functions
	unsigned nextPrime( unsigned start );
	unsigned (*UserHash)( const KeyType& key );

	ObjType NULL_ITEM;	//used for returns of not found

};







//===============================================================
//Implementation of constructor, destructor, and member functions
//Necessary location for appropriate template enstantiation.
//===============================================================
template <class KeyType, class ObjType>
JHashtable<KeyType,ObjType>::JHashtable( unsigned initialCapacity, 
										float loadFactor )
{

	m_count = 0;
	m_tableSize = initialCapacity;
	m_loadFactor = loadFactor;
	m_threshold = (unsigned)(initialCapacity * loadFactor);

	//initialize and set to null
	//==========================
	m_table = new JHashtableEntry*[m_tableSize];
	for( unsigned i = 0; i < m_tableSize; i++ )
		m_table[i] = NULL;

	//nullify the user hash function pointer
	UserHash = NULL;
}

template <class KeyType, class ObjType>
JHashtable<KeyType,ObjType>::~JHashtable( )
{
	clear();
	delete [] m_table;
}

template <class KeyType, class ObjType>
bool
JHashtable<KeyType,ObjType>::contains( const ObjType& value ) const
{
	JHashtableEntry** tab = m_table;
	for( unsigned i = 0; i < m_tableSize; i++ )
	{
		for( JHashtableEntry* e = tab[i]; e != NULL; e = e->next )
		{
			if ( e->value == value )
				return true;
		}
	}

	return false;
}

template <class KeyType, class ObjType>
bool
JHashtable<KeyType,ObjType>::containsKey( const KeyType& key ) const
{
	JHashtableEntry** tab = m_table;
	unsigned hash = (*UserHash)(key);
	
	unsigned index = hash % m_tableSize;

	for( JHashtableEntry* e = tab[index]; e != NULL; e = e->next )
	{
		if ( e->hash == hash && e->key == key )
			return true;
	}

	return false;
}



template <class KeyType, class ObjType>
const ObjType&
JHashtable<KeyType,ObjType>::get( const KeyType& key )
{
	JHashtableEntry** tab = m_table;
	unsigned hash = (*UserHash)(key);
	unsigned index = hash % m_tableSize;

	for( JHashtableEntry* e = tab[index]; e != NULL; e = e->next )
	{
		if ( e->hash == hash && e->key == key )
			return e->value;
	}
	
	return NULL_ITEM; //if not found
}

template <class KeyType, class ObjType>
void
JHashtable<KeyType,ObjType>::rehash()
{
	unsigned oldTableSize = m_tableSize;
	JHashtableEntry** oldTable = m_table;

	unsigned newTableSize = nextPrime( 2 * oldTableSize );
	JHashtableEntry** newTable = new JHashtableEntry*[newTableSize];
	unsigned i;
	for( i = 0; i < newTableSize; i++ )
		newTable[i] = NULL;

	m_threshold = (unsigned)(newTableSize * m_loadFactor);
	m_table = newTable;

	//copy all the entries from the old to the new table
	for( i = 0; i < oldTableSize; i++ )
	{
		for( JHashtableEntry* old = oldTable[i]; old != NULL; )
		{
			JHashtableEntry* e = old;
			old = old->next;

			unsigned index = e->hash % newTableSize;
			e->next = newTable[index];
			newTable[index] = e;
		}
	}

	m_tableSize = newTableSize;

	delete [] oldTable;
}















template <class KeyType, class ObjType>
ObjType
JHashtable<KeyType,ObjType>::put( const KeyType& key, const ObjType& value )
{
	JHashtableEntry** tab = m_table;
	unsigned hash = (*UserHash)(key);
	unsigned index = hash % m_tableSize;

	//Makes sure the key is not already in the hashtable
	//replace item if found
	JHashtableEntry* e;
	for( e = tab[index]; e != NULL; e = e->next )
	{
		if ( (e->hash == hash) && e->key == key )
		{
			ObjType old = e->value;
			e->value = value;
			return old;
		}
	}
	//Rehash the table if the threshold is exceeded
	if ( m_count >= m_threshold )
	{
		rehash();
		return put(key, value);
	}

	//Creates the new entry here
	e = new JHashtableEntry();
	e->hash = hash;
	e->key = key;
	e->value = value;
	e->next = tab[index];
	tab[index] = e;
	m_count++;
	return NULL_ITEM;
}

template <class KeyType, class ObjType>
ObjType
JHashtable<KeyType,ObjType>::remove( const KeyType& key )
{
	JHashtableEntry** tab = m_table;
	unsigned hash = (*UserHash)(key);
	unsigned index = hash % m_tableSize;
	
	for( JHashtableEntry* e = tab[index], *prev = NULL; e != NULL; 
	                                      prev = e, e = e->next)
	{
		if ( e->hash == hash && e->key == key )
		{
			if ( prev != NULL )
				prev->next = e->next;
			else
				tab[index] = tab[index]->next;

			ObjType theReturn = e->value;
			delete e;
			m_count--;	//decrement counter
			return theReturn;
		}
	}

	return NULL_ITEM;
}


template <class KeyType, class ObjType>
void
JHashtable<KeyType,ObjType>::clear()
{
	JHashtableEntry** tab = m_table;
	
	for(unsigned i = 0; i < m_tableSize; i++ )
	{
		JHashtableEntry* e = tab[i];
		while( e != NULL )
		{
			JHashtableEntry* tmp = e;
			e = e->next;
			delete tmp;
		}
		
		tab[i] = NULL;
	}

	//reset the counter
	m_count = 0;
}

template <class KeyType, class ObjType>
unsigned
JHashtable<KeyType,ObjType>::nextPrime( unsigned start )
{
	if( start % 2 == 0 )
		start++;

	unsigned i;

	for( ; ; start += 2 )
	{
		for( i = 3; i * i <= start; i += 2 )
			if( start % i == 0 )
				break;

		if( i * i > start )
			return start;
	}
}

#endif
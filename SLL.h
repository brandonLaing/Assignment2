#pragma once

#include "SLLNode.h"
#include <stdexcept>

/// <summary>
/// Single linked list data holder
/// </summary>
/// <typeparam name="T"></typeparam>
template <typename T>
class SLL
{
public:
	/// <summary>
	/// First node in sequence
	/// </summary>
	SLLNode<T>* _head;
	/// <summary>
	/// Last node in the sequence
	/// </summary>
	SLLNode<T>* _tail;
	/// <summary>
	/// Number of items in the list
	/// </summary>
	size_t _numItems;

	/// <summary>
	/// Default Constructor
	/// </summary>
	SLL();

	/// <summary>
	/// Deconstructor
	/// </summary>
	~SLL();

	/// <summary>
	/// Puts item on the front of the list
	/// </summary>
	/// <param name="data">Data to be stored</param>
	void PushFront(const T& data);
	/// <summary>
	/// Puts item on the end of the list
	/// </summary>
	/// <param name="data">Data to be stored</param>
	void PushBack(const T& data);
	
	/// <summary>
	/// Removes the first item in the list
	/// </summary>
	/// <returns>Data value of the first item</returns>
	T PopFront();
	/// <summary>
	/// Removed the last item in the list
	/// </summary>
	/// <returns>Data value of the last item</returns>
	T PopBack();

	/// <summary>
	/// Returns the first item in the list
	/// </summary>
	/// <returns></returns>
	T Front() const;
	/// <summary>
	/// Returns the last item in the list
	/// </summary>
	/// <returns></returns>
	T Back() const;

	/// <summary>
	/// Checks if the list is empty
	/// </summary>
	/// <returns>True for empty, False for not empty</returns>
	bool Empty() const;

	/// <summary>
	/// Inserts a value at a given position
	/// </summary>
	/// <param name="index">Position to insert at</param>
	/// <param name="data">Data to insert in the position</param>
	void Insert(size_t index, const T& data);

	/// <summary>
	/// Removes value at a given index
	/// </summary>
	/// <param name="index">Index to remove at</param>
	/// <returns>Returns if item was successfully removed</returns>
	bool Remove(size_t index);

	/// <summary>
	/// Tries to find the position of a value in the list
	/// </summary>
	/// <param name="item">Value to be searched for</param>
	/// <returns>Returns position if found and the size if not found</returns>
	size_t Find(const T& item) const;
};

template<typename T>
SLL<T>::SLL()
{
	this->_head = nullptr;
	this->_tail = nullptr;

	this->_numItems = 0;
}

template<typename T>
SLL<T>::~SLL()
{
	SLLNode<T>* current = this->_head;
	while (current != nullptr)
	{
		SLLNode<T>* nextNode = this->_head;
		delete current;
		current = nextNode;
	}
	
}

template<typename T>
void SLL<T>::PushFront(const T& data)
{
	SLLNode<T>* newNode = new SLLNode<T>(data, nullptr);

	// checks if list is empty
	if (_head == nullptr)
	{
		this->_head = newNode;
		this->_tail = newNode;
	}
	// if not add before head
	else
	{
		newNode->_next = this->_head;
		this->_head = newNode;
	}

	this->_numItems++;
}

template<typename T>
void SLL<T>::PushBack(const T& data)
{
	SLLNode<T>* newNode = new SLLNode<T>(data);

	// checks if the list is empty
	if (this->_tail == nullptr)
	{
		this->_head = newNode;
		this->_tail = newNode;
	}
	// adds to tail if not
	else
	{
		this->_tail->_next = newNode;
		this->_tail = newNode;
	}
	
	this->_numItems++;
}

template<typename T>
T SLL<T>::PopFront()
{
	// throws error if head is empty
	if (this->_head == nullptr)
		throw std::out_of_range("List is empty");

	// temp holder for dead data
	T tempData = this->_head->_data;
	
	if (this->_tail == this->_head)
	{
		// if there is one item in the list delete the node and set head and tail to nullptr
		delete this->_head;
		this->_head = nullptr;
		this->_tail = nullptr;
	}
	else
	{
		// if there are 2 or more items set hold the 2nd node
		SLLNode<T>* temp = this->_head->_next;
		// delete the first node
		delete this->_head;
		// then make the second node the head
		this->_head = temp;
	}

	this->_numItems--;
	return tempData;
}

template<typename T>
T SLL<T>::PopBack()
{
	// checks if the list is empty
	if (this->_head == nullptr)
		throw std::out_of_range("List is empty");

	// hold the data
	T tempData = this->_tail->_data;

	// check if there is one item in the list
	if (this->_tail == this->_head)
	{
		// delete the had and set nullptr to empty
		delete this->_head;
		this->_head = nullptr;
		this->_tail = nullptr;
	}
	else
	{
		// get the second to last item
		for (SLLNode<T>* current = this->_head; current != this->_tail; current = current->_next)
		{
			// once we have the second to last node
			if (current->_next == this->_tail)
			{
				// hold the tail
				SLLNode<T>* temp = this->_tail;
				// make the tail our current node
				this->_tail = current;
				// remove the reference to the old node
				this->_tail->_next = nullptr;
				// delete the temp which was our old node then end the loop
				delete temp;
				break;
			}
		}
	}

	this->_numItems--;
	return tempData;
}

template<typename T>
T SLL<T>::Front() const
{
	if (this->_head == nullptr)
		throw std::out_of_range("List is empty");

	return this->_head->_data;
}

template<typename T>
T SLL<T>::Back() const
{
	if (this->_tail == nullptr)
		throw std::out_of_range("List is empty");

	return this->_tail->_data;
}

template<typename T>
bool SLL<T>::Empty() const
{
	return this->_head == nullptr;
}

template<typename T>
void SLL<T>::Insert(size_t index, const T& data)
{
	// if were inserting an the front push front
	if (index == 0)
	{
		PushFront(data);
		return;
	}

	// adding at or past the end push back
	if (index >= this->_numItems)
	{
		PushBack(data);
		return;
	}

	// find the previous node of the one we are looking to add
	SLLNode<T>* previous = this->_head;
	for (size_t i = 1; i < index; i++)
		previous = previous->_next;

	// Make the new node and set its next to the next of the previous
	SLLNode<T>* newNode = new SLLNode<T>(data, previous->_next);
	// then set the previous next to the new node
	previous->_next = newNode;
	this->_numItems++;

}

template<typename T>
bool SLL<T>::Remove(size_t index)
{
	// check if list is empty
	if (index >= this->_numItems)
		return false;

	// if removing the first pop the front
	if (index == 0)
	{
		PopFront();
		return true;
	}

	// find the previous
	SLLNode<T>* prev = this->_head;
	for (size_t i = 1; i < index; i++)
		prev = prev->_next;

	// get the target
	SLLNode<T>* target = prev->_next;
	// set the prev nodes next to the target nodes next
	prev->_next = target->_next;

	// check if we are deleting the end
	if (target == _tail)
		_tail = prev;
	// delete node
	delete target;
	this->_numItems--;

	return true;
}

template<typename T>
size_t SLL<T>::Find(const T& item) const
{
	size_t count = 0;
	for (SLLNode<T>* current = this->_head; current != nullptr; current = current->_next)
	{
		if (current->_data == item)
			return count;
		count++;
	}

	return this->_numItems	;
}

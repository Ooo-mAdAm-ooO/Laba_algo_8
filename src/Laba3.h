#include <iostream>

template<typename T>
class List
{
public:
	List();
	~List();
	void push_back(T data, uint8_t priority = 0);
	void push_front(T data, uint8_t priority = 3);
	void pop_back();
	void pop_front();
	void removeAt(const int index);
	void clear();
	int getSize() { return Size; }

	void push_priority(T data, uint8_t priority);

	T& operator[](const int index);
	bool isEmpty() { return Size == 0; }

private:
	template<typename U>
	class Node
	{
	public:
		U data;
		Node<U>* pNext;
		uint8_t priority;
		Node(U data = U(), uint8_t priority = 0, Node<U>* pNext = nullptr)
			: data(data), pNext(pNext), priority(priority) {
		}
	};
	int Size;
	Node<T>* head;
};

template<typename T>
List<T>::List() : Size(0), head(nullptr) {}

template<typename T>
List<T>::~List() { clear(); }

template<typename T>
void List<T>::push_back(T data, uint8_t priority)
{
	if (head == nullptr)
		head = new Node<T>(data, priority);
	else
	{
		Node<T>* current = head;
		while (current->pNext != nullptr)
			current = current->pNext;
		current->pNext = new Node<T>(data, priority);
	}
	Size++;
}

template<typename T>
void List<T>::push_front(T data, uint8_t priority)
{
	head = new Node<T>(data, priority, head);
	Size++;
}

template<typename T>
void List<T>::pop_back()
{
	if (!head) { std::cout << "Список пуст.\n"; return; }

	if (!head->pNext)
	{
		delete head;
		head = nullptr;
	}
	else
	{
		Node<T>* previous = head;
		while (previous->pNext->pNext != nullptr)
			previous = previous->pNext;
		delete previous->pNext;
		previous->pNext = nullptr;
	}
	Size--;
}

template<typename T>
void List<T>::pop_front()
{
	if (!head) { std::cout << "Список пуст.\n"; return; }
	Node<T>* toDelete = head;
	head = head->pNext;
	delete toDelete;
	Size--;
}

template<typename T>
void List<T>::push_priority(T data, uint8_t priority)
{
	Node<T>* newNode = new Node<T>(data, priority);

	if (!head || priority >= head->priority)
	{
		newNode->pNext = head;
		head = newNode;
	}
	else
	{
		Node<T>* current = head;
		while (current->pNext && current->pNext->priority > priority)
			current = current->pNext;

		newNode->pNext = current->pNext;
		current->pNext = newNode;
	}
	Size++;
}

template<typename T>
void List<T>::removeAt(const int index)
{
	if (index < 0 || index >= Size) { std::cout << "Некорректный индекс.\n"; return; }

	if (index == 0) { pop_front(); return; }

	Node<T>* previous = head;
	for (int i = 0; i < index - 1; i++)
		previous = previous->pNext;
	Node<T>* toDelete = previous->pNext;
	previous->pNext = toDelete->pNext;
	delete toDelete;
	Size--;
}

template<typename T>
void List<T>::clear()
{
	while (Size > 0)
		pop_front();
}

template<typename T>
T& List<T>::operator[](const int index)
{
	int count = 0;
	Node<T>* current = head;
	while (current != nullptr)
	{
		if (count == index)
			return current->data;
		current = current->pNext;
		count++;
	}
	throw std::out_of_range("Индекс вне диапазона");
}




template<typename T>
class Queue {
	List<T> list;
public:
	void push(T data) { list.push_back(data); }
	void pop() { list.pop_front(); }
	T& front() { return list[0]; }
	bool empty() { return list.isEmpty(); }
	int size() { return list.getSize(); }
	void print()
	{
		if (list.isEmpty()) { std::cout << "Очередь пуста.\n"; return; }
		for (int i = 0; i < list.getSize(); i++)
			std::cout << "[" << i << "] " << list[i] << "\n";
	}
};

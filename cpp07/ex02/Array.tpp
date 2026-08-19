#ifndef ARRAY_TPP
# define ARRAY_TPP

template <typename T>
Array<T>::Array(void) : _data(NULL), _size(0)
{}

template <typename T>
Array<T>::Array(unsigned int n) : _data(new T[n]()), _size(n)
{}

template <typename T>
Array<T>::Array(Array const &other)
{
	*this = other;
}

template <typename T>
Array<T> &Array<T>::operator=(Array const &other)
{
	T				*new_data;
	unsigned int	i;

	if (this == &other)
		return (*this);
	new_data = NULL;
	if (other._size > 0)
	{
		new_data = new T[other._size]();
		i = 0;
		while (i < other._size)
		{
			new_data[i] = other._data[i];
			i++;
		}
	}
	delete[] _data;
	_data = new_data;
	_size = other._size;
	return (*this);
}

template <typename T>
Array<T>::~Array(void)
{
	delete[] _data;
}

template <typename T>
T&	Array<T>::operator[](unsigned int index)
{
	if (index >= _size)
		throw OutOfBoundsException();
	return (_data[index]);
}

template <typename T>
const T&	Array<T>::operator[](unsigned int index) const
{
	if (index >= size)
		throw OutOfBoundsException();
	return (_data[index]);
}

template <typename T>
unsigned int Array<T>::size(void) const
{
	return (_size);
}

template <typename T>
const char* Array<T>::OutOfBoundsException::what(void) const throw()
{
	return ("Error: Array out of bounds");
}

#endif
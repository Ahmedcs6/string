#pragma once
#include <cstddef>
#include <ios>
#include <iostream>
#include <optional>
#include <string>
#include <algorithm>
#include <cstring>
#include <limits>
class string
{
    public:
    string() : _size(0), _capacity(0), _data(nullptr)
    {
    }
    string(const char *str)
    {
        size_t size = strlen(str);
        _size = size;
        _capacity = 2 * size + 1;
        _data = new char[_capacity];
        std::copy(str, str + _size, _data);
        _data[_size] = '\0';
    }
    string(const string& other) : _size(other._size), _capacity(other._capacity), _data(new char[other._capacity])
    {
        std::copy(other._data, other._data + _size, _data);
        _data[_size] = '\0';
    }

    string(string&& other) : _size(other._size), _capacity(other._capacity), _data(other._data)
    {
        other._size = 0;
        other._capacity = 0;
        other._data = nullptr;
    }
    ~string()
    {
        delete[] _data;
    }
    char& operator[](size_t index) {return _data[index];}
    const char& operator[](size_t index) const { return _data[index]; }
    string& operator+=(char value) {
        if(!_data)
        {
            _capacity = 2;
            _data = new char[_capacity];
        }
        if (_size == _capacity) {
            this->reserve(2*_capacity);
        }
        _data[_size++] = value;
        _data[_size] = '\0';
        return *this;
    }
    string& operator+=(const string& other) {
        if(!_data)
        {
            _capacity = 2 * other._size;
            _data = new char[_capacity];
        }
        if (_size + other._size > _capacity) {
            this->reserve(2* (_size + other._size));
        }
        std::copy(other._data, other._data + other._size, _data + _size);
        _size += other._size;
        _data[_size] = '\0';
        return *this;
    }
    string& operator+=(const char* other) {
        size_t otherSize = strlen(other);
        if(!otherSize)return *this;
        if(!_data)
        {
            _capacity = 2 * otherSize;
            _data = new char[_capacity];
        }
        if (_size + otherSize > _capacity) {
            this->reserve(2* (_size + otherSize));
        }
        std::copy(other, other + otherSize, _data + _size);
        _size += otherSize;
        _data[_size] = '\0';
        return *this;
    }
    string& operator=(const string& other) {
        if(!other._data)
        {
            _size = 0;
            return *this;
        }
        if (this != &other) {
            _size = other._size;
            if(_capacity < _size)
            {
                delete[] _data;
                _capacity = _size * 2;
                _data = new char[_capacity];
            }
            std::copy(other._data, other._data + _size, _data);
        }
        _data[_size] = '\0';
        return *this;
    }
    string& operator=(const char* other) {
        size_t otherSize = strlen(other);
        _size = otherSize;
        if(!_data)
        {
            _capacity = 2 * _size;
            _data = new char[_capacity];
        }
        if (_size > _capacity) {
            _capacity = _size * 2;
            char* newData = new char[_capacity];
            delete[] _data;
            _data = newData;
        }
        std::copy(other, other + _size, _data);
        _data[_size] = '\0';
        return *this;
    }
    string& operator=(string &&other) {
        if (this != &other) {
            delete[] _data;
            _size = other._size;
            _capacity = other._capacity;
            _data = other._data;
            other._data = nullptr;
            other._size = 0;
            other._capacity = 0;
        }
        return *this;
    }
    string operator+(const string &other) const
    {
        string re;
        re._size = _size + other._size;
        re._capacity = re._size * 2;
        re._data = new char[re._capacity];
        std::copy(_data, _data + _size, re._data);
        std::copy(other._data, other._data + other._size, re._data + _size);
        re._data[re._size] = '\0';
        return re;
    }
    friend std::ostream& operator<<(std::ostream&out, const string &other);
    friend std::istream& operator>>(std::istream&in,string &other);
    //=================== utility
    const char * c_str() const{return _data;}
    void push_back(char ch){*this += ch;}
    char pop_back()
    {
        char re = _data[--_size];
        _data[_size] = '\0';
        return re;
    }
    size_t size() const {return _size;}
    char& at(size_t index) {
        if (index >= _size) {
            throw std::out_of_range("string::at index out of range");
        }
        return _data[index];
    }
    const char& at(size_t index) const {
        if (index >= _size) {
            throw std::out_of_range("string::at index out of range");
        }
        return _data[index];
    }
    void clear()
    {
        _size = 0;
        if(_data)_data[_size] = '\0';
    }
    void resize(size_t size, char post = ' ')
    {
        if(size > _size)
        {
            if(size >= _capacity)this->reserve(2 * (size));
            // __builtin_memset(_data + _size, post, size - _size);
            std::memset(_data + _size, post, size - _size);
        }
        _data[_size = size] = '\0';
    }
    void reserve(size_t newCapacity)
    {
        if(newCapacity > _capacity)
        {
            char *newData = new char[newCapacity];
            std::copy(_data, _data+_size, newData);
            delete [] _data;
            _data = newData;
            _capacity = newCapacity;
            _data[_size]='\0';
        }
    }
    bool empty() const {return _size == 0;}
    char front() const {return _data[0];}
    char back() const {return _data[_size-1];}
    string& append(const string& str)
    {
        *this += str;
        return *this;
    }
    string& append (const string& str, size_t subpos, size_t sublen)
    {
        if(_size + sublen > _capacity)this->reserve(2 * (_size + sublen));
        std::copy(str._data + subpos, str._data + subpos + sublen, _data + _size);
        _size += sublen;
        _data[_size] = '\0';
        return *this;
    }
    string& append (const char* s)
    {
        *this += s;
        return *this;
    }
    string& append (const char* s, size_t n)
    {
        for(int i = 0;i < n;i++)*this += s[i];
        return *this;
    }
    string& append (size_t n, char c)
    {
        this->resize(n+_size, c);
        return *this;
    }
    string& assign (const string& str)
    {
        *this = str;
        return *this;
    }
    string& assign (const string& str, size_t subpos, size_t sublen)
    {
        if(sublen >= _capacity)this->reserve(2 * sublen);
        std::copy(str._data + subpos, str._data + subpos + sublen, _data);
        _size = sublen;
        _data[_size] = '\0';
        return *this;
    }
    string& assign (const char* s)
    {
        *this = s;
        return *this;
    }
private:
    size_t _size;
    size_t _capacity;
    char* _data;
};
std::ostream& operator<<(std::ostream&out, const string &other)
{
    out.write(other._data, other._size);
    return out;
}

std::istream& operator>>(std::istream&in,string &other)
{
    other = "";
    in >> std::ws;
    while(in.peek()!=' ' && in.peek()!='\n'&&in.peek()!=EOF)
    {
        other += in.get();
    }
    return in;
}

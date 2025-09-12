#pragma once
#include <cstddef>
#include <iostream>
#include <string>
#include <cstring>
#ifdef __GNUC__
#define MEMCOPY __builtin_memcpy
#define MEMSET __builtin_memset
#else
#define MEMCOPY std::memcpy
#define MEMSET std::memset
#endif
namespace cu
{
    class string
    {
        private:
        static constexpr size_t SSC = 31;
        alignas(16) char _sso[SSC]{};
        size_t _size;
        size_t _capacity;
        char* _data;
        public:
        constexpr string() noexcept :
        _size(0),
        _capacity(SSC),
        _data(_sso)
        {}
        string(const char *str) :
        _size(strlen(str))
        {
            if(_size >= SSC)
            {
                _capacity = 2 * _size + 1;
                _data = new char[_capacity];
            }
            else
            {
                _capacity = SSC;
                _data = _sso;
            }
            MEMCOPY(_data, str, _size);
            _data[_size] = '\0';
        }
        string(const string& other) :
        _size(other._size)
        {
            if(_size >= SSC)
            {
                _capacity = 2 * _size + 1;
                _data = new char[_capacity];
            }
            else
            {
                _capacity = SSC;
                _data = _sso;
            }
            MEMCOPY(_data,other._data, _size);
            _data[_size] = '\0';
        }
        string(string&& other) noexcept :
        _size(other._size),
        _capacity(other._capacity)
        {
            if(other._data != other._sso)_data = other._data;
            else
            {
                _data = _sso;
                MEMCOPY(_data,other._data, _size);
                _data[_size] = '\0';
            }
            other._size = 0;
            other._capacity = SSC;
            other._sso[0] = '\0';
            other._data = other._sso;
        }
        ~string() noexcept
        {
            if(_data != _sso)delete[] _data;
        }
        char& operator[](size_t index) noexcept {return _data[index];}
        const char& operator[](size_t index) const noexcept { return _data[index]; }
        string& operator+=(char value)
        {
            if (_size + 1 == _capacity)[[unlikely]]{
                this->reserve(2*_capacity+1);
            }
            _data[_size++] = value;
            _data[_size] = '\0';
            return *this;
        }
        string& operator+=(const string& other)
        {
            if (_size + other._size >= _capacity) {
                this->reserve(2* (_size + other._size) + 1);
            }
            MEMCOPY(_data + _size, other._data, other._size);
            _size += other._size;
            _data[_size] = '\0';
            return *this;
        }
        string& operator+=(const char* other) {
            size_t otherSize = strlen(other);
            if (_size + otherSize >= _capacity) {
                this->reserve(2* (_size + otherSize) + 1);
            }
            MEMCOPY(_data + _size , other, otherSize);
            _size += otherSize;
            _data[_size] = '\0';
            return *this;
        }
        string& operator=(const char* other)
        {
            size_t otherSize = strlen(other);
            _size = otherSize;
            if (_size >= _capacity) {
                this->reserve(2 * _size + 1);
            }
            MEMCOPY(_data, other, _size);
            _data[_size] = '\0';
            return *this;
        }
        string& operator=(const string& other)
        {
            if (this != &other)
            {
                _size = other._size;
                if(_size >= _capacity)this->reserve(2*_size+1);
                MEMCOPY(_data,  other._data, _size);
                _data[_size] = '\0';
            }
            return *this;
        }
        string& operator=(string &&other) noexcept
        {
            if (this != &other)
            {
                _size = other._size;
                if(other._data != other._sso)
                {
                    if(_data != _sso)delete [] _data;
                    _data = other._data;
                    _capacity = other._capacity;
                }
                else
                {
                    if(_data != _sso)delete[] _data;
                    _data = _sso;
                    _capacity = SSC;
                    MEMCOPY(_data, other._data, _size);
                    _data[_size] = '\0';
                }
                other._size = 0;
                other._capacity = SSC;
                other._data = other._sso;
            }
            return *this;
        }
        string operator+(const string &other) const
        {
            string re;
            re._size = _size + other._size;
            if(re._size >= SSC)
                re._capacity = 2 * re._size + 1,
                re._data = new char[re._capacity];
            else
                re._capacity = SSC,
                re._data = re._sso;
            MEMCOPY(re._data, _data, _size);
            MEMCOPY(re._data + _size , other._data,other._size);
            re._data[re._size] = '\0';
            return re;
        }
        friend std::ostream& operator<<(std::ostream&out, const string &other);
        friend std::istream& operator>>(std::istream&in,string &other);
        //================utility
        void reserve(size_t newCapacity)
        {
            if(newCapacity > _capacity)
            {
                char *newData = new char[newCapacity];
                MEMCOPY(newData, _data, _size);
                if(_data != _sso)delete [] _data;
                _data = newData;
                _capacity = newCapacity;
                _data[_size] = '\0';
            }
        }
        [[nodiscard]]
        const char * c_str() const noexcept {return _data;}
        [[nodiscard]]
        const char * data() const noexcept {return _data;}
        [[nodiscard]]
        char * data() noexcept {return _data;}
        void push_back(char ch){*this += ch;}
        char pop_back() noexcept
        {
            char re = _data[--_size];
            _data[_size] = '\0';
            return re;
        }
        [[nodiscard]]
        constexpr size_t size() const noexcept {return _size;}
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
        constexpr void clear() noexcept
        {
            _size = 0;
            if(_data != _sso)delete [] _data;
            _data = _sso, _capacity = SSC;
            _data[_size] = '\0';
        }
        void resize(size_t size, char post = ' ')
        {
            if(size > _size)
            {
                if(size >= _capacity)this->reserve(2 * size + 1);
                MEMSET(_data + _size, post, size - _size);
            }
            _size = size;
            _data[_size] = '\0';
        }
        constexpr bool empty() const noexcept {return _size == 0;}
        [[nodiscard]]char front() const noexcept {return _data[0];}
        [[nodiscard]]char back() const noexcept {return _data[_size-1];}
        string& append(const string& str)
        {
            *this += str;
            return *this;
        }
        string& append (const string& str, size_t subpos, size_t sublen)
        {
            if(_size + sublen > _capacity)this->reserve(2 * (_size + sublen) + 1);
            MEMCOPY(_data + _size, str._data + subpos, sublen);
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
            if(_size + n >= _capacity)this->reserve(2*(n+_size) + 1);
            MEMCOPY(_data + _size, s, n);
            _data[_size += n] = '\0';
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
            if(sublen >= _capacity)this->reserve(2 * sublen + 1);
            MEMCOPY(_data, str._data + subpos,sublen);
            _size = sublen;
            _data[_size] = '\0';
            return *this;
        }
        string& assign (const char* s)
        {
            *this = s;
            return *this;
        }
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
}

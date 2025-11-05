#include <cstddef>
#include <memory>
#include <algorithm>
#include <initializer_list>

template <typename T>
class vector {
private:
    T* data_ptr = nullptr;
    size_t size_ = 0;
    size_t cap_ = 0; 

    void grow() {
        size_t new_cap_ = cap_?cap_*2:1;
        T* new_data_ptr = static_cast<T*>(::operator new(sizeof(T) * new_cap_));
        for (size_t i = 0; i < size_; ++i){
            new (new_data_ptr + i) T(std::move(data_ptr[i]));
             data_ptr[i].~T();  
        }
        if (data_ptr) {
            ::operator delete(data_ptr);
        
    }

    data_ptr = new_data_ptr;
    cap_ = new_cap_;
        };
    
public:
    vector() = default; 
    
    vector(const vector& other) : size_(other.size_),cap_(other.cap_) {
    data_ptr = static_cast<T*>(::operator new(sizeof(T) * cap_));
    for (size_t i = 0; i < size_; ++i) {
        new (data_ptr + i) T(other.data_ptr[i]);
    }
}

vector(std::initializer_list<T> init) : size_(init.size()), cap_(init.size()) {
    data_ptr = static_cast<T*>(::operator new(sizeof(T) * cap_));
    size_t i = 0;
    for (const auto& elem : init) {
        new (data_ptr + i) T(elem);
        ++i;
    }
}


    
~vector() {
    if (data_ptr) {
            for (std::size_t i = 0; i < size_; ++i) {
                data_ptr[i].~T();
            }
            ::operator delete(data_ptr);
        }
}
void push_back(const T& value){
    if (size_ == cap_){
        grow();
    }
    new (data_ptr + size_) T(value);
    ++size_;
}
void push_back(T&& value){ 
    if (size_ == cap_){
        grow();
    }
    new (data_ptr + size_) T(std::move(value));
    ++size_;
}


size_t size() const { return size_; }
size_t capacity() const { return cap_; }
bool empty() const { return size_ == 0; }
T& operator[](size_t i) { return data_ptr[i]; }
const T& operator[](size_t i) const { return data_ptr[i]; }
T* begin() { return data_ptr; }
T* end() { return data_ptr + size_; }
const T* begin() const { return data_ptr; }
const T* end() const { return data_ptr + size_; }

vector& operator=(const vector& other){
    if (this != &other){
        if (data_ptr) {
                for (std::size_t i = 0; i < size_; ++i) {
                    data_ptr[i].~T();
                }
                ::operator delete(data_ptr);
            }

            size_ = other.size_;
            cap_ = other.cap_;
            if (cap_ > 0) {
                data_ptr = static_cast<T*>(::operator new(sizeof(T) * cap_));
                for (std::size_t i = 0; i < size_; ++i) {
                    new (data_ptr + i) T(other.data_ptr[i]);
                }
            } else {
                data_ptr = nullptr;
            }
        }
    return *this;
}

void pop_back(){
    if (size_ > 0){
        data_ptr[size_ - 1].~T();
        --size_;
    }
}

void clear(){
    for(size_t i = 0; i<size_; ++i){
        data_ptr[i].~T();
    }
    size_ = 0;
}

};
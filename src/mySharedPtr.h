#ifndef MY_SHARED_PTR_H
#define MY_SHARED_PTR_H

#include <atomic>
#include <functional>
#include <memory>
#include <cstddef>
#include <utility>

template<typename T, typename Deleter = std::default_delete<T>>
class mySharedPtr {
private:
    T* ptr_ = nullptr;
    int* count_ = nullptr;
    Deleter deleter_;

    void release() {
        if (count_ && --(*count_) == 0) {
            if (ptr_) deleter_(ptr_);
            delete count_;
        }
        ptr_ = nullptr;
        count_ = nullptr;
    }

public:
    mySharedPtr() : ptr_(nullptr), count_(nullptr), deleter_() {}

    explicit mySharedPtr(T* ptr)
        : ptr_(ptr), count_(ptr ? new int(1) : nullptr), deleter_() {}

    mySharedPtr(T* ptr, Deleter d)
        : ptr_(ptr), count_(ptr ? new int(1) : nullptr), deleter_(std::move(d)) {}

    mySharedPtr(const mySharedPtr& other)
        : ptr_(other.ptr_), count_(other.count_), deleter_(other.deleter_) {
        if (count_) ++(*count_);
    }

    mySharedPtr& operator=(const mySharedPtr& other) {
        if (this != &other) {
            release();
            deleter_ = other.deleter_;
            ptr_ = other.ptr_;
            count_ = other.count_;
            if (count_) ++(*count_);
        }
        return *this;
    }

    mySharedPtr(mySharedPtr&& other) noexcept
        : ptr_(other.ptr_), count_(other.count_), deleter_(std::move(other.deleter_)) {
        other.ptr_ = nullptr;
        other.count_ = nullptr;
    }

    mySharedPtr& operator=(mySharedPtr&& other) noexcept {
        if (this != &other) {
            release();
            ptr_ = other.ptr_;
            count_ = other.count_;
            deleter_ = std::move(other.deleter_);
            other.ptr_ = nullptr;
            other.count_ = nullptr;
        }
        return *this;
    }

    ~mySharedPtr() { release(); }

    size_t use_count() const {
        return count_ ? static_cast<size_t>(*count_) : 0;
    }

    void reset() { release(); }

    void reset(T* other) {
        release();
        ptr_ = other;
        count_ = other ? new int(1) : nullptr;
    }

    T* get() const { return ptr_; }
    T& operator*() const { return *ptr_; }
    T* operator->() const { return ptr_; }
    explicit operator bool() const { return ptr_ != nullptr; }
};

#endif
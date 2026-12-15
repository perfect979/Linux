#include "mySharedPtr.h"

// ========== 私有辅助函数 ==========
template<typename T, typename Deleter>
void mySharedPtr<T, Deleter>::release() {
    if (count_ && --(*count_) == 0) {
        if (ptr_) deleter_(ptr_);
        delete count_;
    }
    ptr_ = nullptr;
    count_ = nullptr;
}

// ========== 构造函数 ==========
template<typename T, typename Deleter>
mySharedPtr<T, Deleter>::mySharedPtr()
    : count_(nullptr), ptr_(nullptr), deleter_() {}

template<typename T, typename Deleter>
mySharedPtr<T, Deleter>::mySharedPtr(T* ptr)
    : ptr_(ptr), count_(ptr ? new int(1) : nullptr), deleter_() {}

template<typename T, typename Deleter>
mySharedPtr<T, Deleter>::mySharedPtr(T* ptr, Deleter d)
    : ptr_(ptr), count_(ptr ? new int(1) : nullptr), deleter_(std::move(d)) {}

template<typename T, typename Deleter>
mySharedPtr<T, Deleter>::mySharedPtr(const mySharedPtr& other)
    : ptr_(other.ptr_), count_(other.count_), deleter_(other.deleter_) {
    if (count_) ++(*count_);
}

// ========== 拷贝赋值 ==========
template<typename T, typename Deleter>
mySharedPtr<T, Deleter>& mySharedPtr<T, Deleter>::operator=(const mySharedPtr& other) {
    if (this != &other) {
        release();
        deleter_ = other.deleter_;
        ptr_ = other.ptr_;
        count_ = other.count_;
        if (count_) ++(*count_);
    }
    return *this;
}

// ========== 移动构造 ==========
template<typename T, typename Deleter>
mySharedPtr<T, Deleter>::mySharedPtr(mySharedPtr&& other) noexcept
    : ptr_(other.ptr_), count_(other.count_), deleter_(std::move(other.deleter_)) {
    other.ptr_ = nullptr;
    other.count_ = nullptr;
}

// ========== 移动赋值 ==========
template<typename T, typename Deleter>
mySharedPtr<T, Deleter>& mySharedPtr<T, Deleter>::operator=(mySharedPtr&& other) noexcept {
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

// ========== 析构 ==========
template<typename T, typename Deleter>
mySharedPtr<T, Deleter>::~mySharedPtr() { release(); }

// ========== 接口 ==========
template<typename T, typename Deleter>
size_t mySharedPtr<T, Deleter>::use_count() const {
    return count_ ? static_cast<size_t>(*count_) : 0;
}

template<typename T, typename Deleter>
void mySharedPtr<T, Deleter>::reset() { release(); }

template<typename T, typename Deleter>
void mySharedPtr<T, Deleter>::reset(T* other) {
    release();
    ptr_ = other;
    count_ = other ? new int(1) : nullptr;
}

template<typename T, typename Deleter>
T* mySharedPtr<T, Deleter>::get() const { return ptr_; }

template<typename T, typename Deleter>
T& mySharedPtr<T, Deleter>::operator*() const { return *ptr_; }

template<typename T, typename Deleter>
T* mySharedPtr<T, Deleter>::operator->() const { return ptr_; }

template<typename T, typename Deleter>
mySharedPtr<T, Deleter>::operator bool() const { return ptr_ != nullptr; }

// ========== 显式实例化（关键） ==========
template class mySharedPtr<int>;
template class mySharedPtr<double>;
// 有需要可以继续加，例如：
// template class mySharedPtr<int, std::function<void(int*)>>;
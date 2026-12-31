#ifndef DYNAMIC_LIST_HPP
#define DYNAMIC_LIST_HPP

// Project-owned singly linked list. STL containers are not allowed.
template <typename T>
class DynamicList {
public:
    struct Item {
        T value;
        Item* next;
    };

    DynamicList() = default;
    ~DynamicList();

    DynamicList(const DynamicList&) = delete;
    DynamicList& operator=(const DynamicList&) = delete;

    void pushBack(const T& value);
    int size() const;
    bool isEmpty() const;
    Item* head() const; 
    void clear();

    template <typename Pred> bool removeFirstIf(Pred pred);

private:
    Item* head_ = nullptr;
    Item* tail_ = nullptr;
    int size_ = 0;
};

template <typename T>
DynamicList<T>::~DynamicList() {
    clear();
}

template <typename T>
void DynamicList<T>::pushBack(const T& value) {
    Item* item = new Item{value, nullptr};
    if (head_ == nullptr)
        head_ = item;
    else
        tail_->next = item;
    tail_ = item;
    ++size_;
}

template <typename T>
int DynamicList<T>::size() const {
    return size_;
}

template <typename T>
bool DynamicList<T>::isEmpty() const {
    return size_ == 0;
}

template <typename T>
typename DynamicList<T>::Item* DynamicList<T>::head() const {
    return head_;
}

template <typename T>
void DynamicList<T>::clear() {
    Item* cur = head_;
    while (cur != nullptr) {
        Item* next = cur->next;
        delete cur;
        cur = next;
    }
    head_ = nullptr;
    tail_ = nullptr;
    size_ = 0;
}

template <typename T>
template <typename Pred>
bool DynamicList<T>::removeFirstIf(Pred pred) {
    Item* prev = nullptr;
    Item* cur = head_;
    while (cur != nullptr) {
        if (pred(cur->value)) {
            if (prev == nullptr)
                head_ = cur->next;
            else
                prev->next = cur->next;

            if (cur == tail_)
                tail_ = prev;

            delete cur;
            size_--;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

#endif
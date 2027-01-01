#include "HashTable.hpp"

HashTable::HashTable() = default;

HashTable::~HashTable() {
    for (int i = 0; i < kBucketCount; ++i) {
        for (auto* p = buckets_[i].head(); p != nullptr; p = p->next) {
            delete p->value;
        }
    }
}

void HashTable::insert(Node* node) {
    int index = hash(node->number);
    buckets_[index].pushBack(node);
}

Node* HashTable::find(int number) const {
    int index = hash(number);
    for (auto* p = buckets_[index].head(); p != nullptr; p = p->next) {
        if (p->value->number == number)
            return p->value;
    }
    return nullptr;
}

int HashTable::hash(int number) const {
    return static_cast<unsigned int>(number) % kBucketCount;
}
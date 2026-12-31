#include <iostream>
#include "DynamicList.hpp"

int main() {
    DynamicList<int> l;
    l.pushBack(1);
    l.pushBack(2);
    l.pushBack(3);
    for (auto* p = l.head(); p != nullptr; p = p->next)
        std::cout << p->value << ' ';
    std::cout << '\n' << l.size() << '\n';

    l.clear();
    std::cout << l.size() << ' ' << l.isEmpty() << '\n';

    l.pushBack(9);
    std::cout << l.size() << ' ' << l.head()->value << '\n';
}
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

    DynamicList<int> m;
    m.pushBack(1); m.pushBack(2); m.pushBack(3); m.pushBack(4);

    auto print = [&m]() {
        for (auto* p = m.head(); p; p = p->next) std::cout << p->value << ' ';
        std::cout << "| size=" << m.size() << '\n';
    };
    auto remove = [&m](int v) {
        return m.removeFirstIf([v](int x) { return x == v; });
    };

    remove(3); print();   // middle
    remove(1); print();   // first
    remove(4); print();   // last
    m.pushBack(5); print();
    remove(2); remove(5); print();   // only item
    std::cout << remove(7) << '\n';  // not found
    m.pushBack(8); print();
}
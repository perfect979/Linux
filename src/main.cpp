#include "mySharedPtr.h"
#include <iostream>
#include <vector>
#include <utility>

using namespace std;

struct Tracked {
    int id;
    Tracked(int i) : id(i) { cout << "Tracked " << id << " constructed\n"; }
    ~Tracked() { cout << "Tracked " << id << " destructed\n"; }
    void hello() const { cout << "hello from " << id << "\n"; }
};

int main() {
    cout << "===== 1. 默认构造与带参构造 =====\n";
    mySharedPtr<int> empty;
    cout << "empty.use_count() = " << empty.use_count() << "\n";
    cout << "empty bool = " << static_cast<bool>(empty) << "\n";

    mySharedPtr<int> p1(new int(42));
    cout << "p1.use_count() = " << p1.use_count() << "\n";
    cout << "*p1 = " << *p1 << "\n";

    cout << "\n===== 2. 拷贝构造 =====\n";
    {
        mySharedPtr<int> p2(p1);
        cout << "p1.use_count() = " << p1.use_count() << "\n";
        cout << "p2.use_count() = " << p2.use_count() << "\n";
    }
    cout << "after p2 destroyed, p1.use_count() = " << p1.use_count() << "\n";

    cout << "\n===== 3. 拷贝赋值 =====\n";
    mySharedPtr<int> p3;
    p3 = p1;
    cout << "p3.use_count() = " << p3.use_count() << "\n";
    p3 = p1;
    cout << "after p3 = p1 again, use_count = " << p1.use_count() << "\n";
    p3 = p3;
    cout << "after self-assign, use_count = " << p1.use_count() << "\n";

    cout << "\n===== 4. 移动构造 =====\n";
    mySharedPtr<int> p4(std::move(p1));
    cout << "after move: p1 bool = " << static_cast<bool>(p1) << "\n";
    cout << "p4.use_count() = " << p4.use_count() << "\n";
    cout << "*p4 = " << *p4 << "\n";

    cout << "\n===== 5. 移动赋值 =====\n";
    mySharedPtr<int> p5;
    p5 = std::move(p3);
    cout << "after move assign: p3 bool = " << static_cast<bool>(p3) << "\n";
    cout << "p5.use_count() = " << p5.use_count() << "\n";

    cout << "\n===== 6. reset =====\n";
    p4.reset();
    cout << "after p4.reset(): p4 bool = " << static_cast<bool>(p4) << "\n";
    cout << "p5.use_count() = " << p5.use_count() << "\n";
    p5.reset(new int(99));
    cout << "after p5.reset(new): *p5 = " << *p5 << ", use_count = " << p5.use_count() << "\n";

    cout << "\n===== 7. operator-> 与成员函数 =====\n";
    mySharedPtr<Tracked> t(new Tracked(7));
    t->hello();

    cout << "\n===== 8. 自定义删除器（lambda） =====\n";
    {
        auto del = [](Tracked* p) {
            cout << "custom deleter called for " << p->id << "\n";
            delete p;
        };
        mySharedPtr<Tracked, decltype(del)> td(new Tracked(8), del);
        td->hello();
    }

    cout << "\n===== 9. 空指针构造 =====\n";
    {
        mySharedPtr<int> pnull(nullptr);
        cout << "pnull use_count = " << pnull.use_count() << "\n";
    }

    cout << "\n===== 10. 放入 vector =====\n";
    {
        mySharedPtr<int> vp(new int(123));
        vector<mySharedPtr<int>> vec;
        vec.push_back(vp);
        vec.push_back(std::move(vp));
        cout << "vec.size() = " << vec.size() << "\n";
        cout << "vec[0] use_count = " << vec[0].use_count() << "\n";
        cout << "*vec[0] = " << *vec[0] << ", *vec[1] = " << *vec[1] << "\n";
    }

    cout << "\n===== 11. 析构观测 =====\n";
    {
        mySharedPtr<Tracked> a(new Tracked(1));
        mySharedPtr<Tracked> b(a);
        cout << "a.use_count() = " << a.use_count() << "\n";
    }

    cout << "\n===== done =====\n";
    return 0;
}
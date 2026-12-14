# From C Functions to C++ Objects

The nine existing modules now use classes. This migration emphasizes encapsulation and lifetime management. Inheritance and virtual dispatch are unnecessary for these independent containers.

| C interface | C++ interface | Meaning |
| --- | --- | --- |
| `LinkedQueue queue; linked_queue_init(&queue);` | `ds::LinkedQueue queue;` | Construction establishes the invariant |
| `linked_queue_enqueue(&queue, 10)` | `queue.enqueue(10)` | The object is the implicit receiver (`this`) |
| `queue.size` | `queue.size()` | Read state without allowing external modification |
| `linked_queue_destroy(&queue)` | Automatic at scope exit | Destructor owns cleanup, including early returns |
| `DS_OK` | `ds::Status::OK` | Scoped enumeration |
| `.h` / `.c` | `.hpp` / `.cpp` | C++ interface and implementation |

```cpp
#include "ds/queue/linked_queue.hpp"

int main()
{
    ds::LinkedQueue queue;
    if (queue.enqueue(10) != ds::Status::OK)
    {
        return 1;
    }
    int value = 0;
    return queue.dequeue(&value) == ds::Status::OK && value == 10 ? 0 : 1;
}
```

Start with SeqList to learn public/private members and const methods. Next compare LinkedStack's constructor, push, pop, clear, and destructor. Finally inspect LinkedQueue and LinkedDeque: their internal pointers can refer to embedded sentinel nodes, which explains why blindly copying or moving their bytes is unsafe.

The first version disables copy and move for linked containers explicitly; array containers retain independent value copies. Keep this restriction until you implement deep copy or a move operation that reconnects sentinels. Do not use `memcpy` to copy a linked container.

The algorithms still use handwritten arrays and links. Future reference code follows this C++ style and remains in chat for the learner to type unless direct edits are requested.

#ifndef MYSTRINGLIST_H
#define MYSTRINGLIST_H
#include <memory>
#include <string>


template<typename T>
class MyList {
private:
    struct Node
    {
        T data;
        std::shared_ptr<Node> next;
        Node(T newData)
        {
            data = newData;
            next = nullptr;
        }
    };
    std::shared_ptr<Node> head;
    std::shared_ptr<Node> tail;
    int size;
public:
    MyList()
    {
        size = 0;
        head = nullptr;
        tail = nullptr;
    }
    void PushBack(T newData)
    {
        std::shared_ptr<Node> newNode = std::make_shared<Node>(newData);
        if (!head)
        {
            head = newNode;
            tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }
        size++;
    }
    void PopBack()
    {
        if (!head)
        {
            std::cout << "Lista jest pusta" << std::endl;
            return;
        }
        if (head == tail)
        {
            head = nullptr;
            tail = nullptr;
        }
        else
        {
            std::shared_ptr<Node> current = head;
            while (current->next != tail)
            {
                current = current->next;
            }
            current->next = nullptr;
            tail = current;
        }
        size--;
    }
    T operator[](int i)
    {
        std::shared_ptr<Node> current = head;
        for (int j = 0; j < i; j++)
        {
            current = current->next;
        }
        return current->data;
    }
    int GetSize()
    {
        return size;
    }
};

#endif

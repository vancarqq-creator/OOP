#ifndef STORAGE_H
#define STORAGE_H

#include <vector>

template <typename T>
class Storage
{
public:
    ~Storage()
    {
        for (T *item : _items)
            delete item;
    }

    void add(T *item)
    {
        _items.push_back(item);
    }

    T *getObject(int index) const
    {
        return _items[index];
    }

    int getCount() const
    {
        return static_cast<int>(_items.size());
    }

    void remove(int index)
    {
        delete _items[index];
        _items.erase(_items.begin() + index);
    }

private:
    std::vector<T *> _items;
};

#endif

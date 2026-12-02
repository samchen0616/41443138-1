template <class T>
class ChainIterator {
private:
    ChainNode<T>* current;

public:
    typedef ChainIterator<T> iterator;

    ChainIterator(ChainNode<T>* start = nullptr) : current(start) {}

    T& operator*() const { return current->data; }
    T* operator->() const { return &(current->data); }

    iterator& operator++() {
        current = current->link;
        return *this;
    }

    iterator operator++(int) {
        iterator old = *this;
        current = current->link;
        return old;
    }

    bool operator==(const iterator& right) const {
        return current == right.current;
    }

    bool operator!=(const iterator& right) const {
        return current != right.current;
    }
};

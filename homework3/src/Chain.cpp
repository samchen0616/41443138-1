template <class T>
class Chain {
protected:
    ChainNode<T>* header;

public:
    typedef ChainIterator<T> iterator;

    Chain() {
        header = new ChainNode<T>(T(), nullptr);
        header->link = header;
    }

    
    void clearDataNodes() {
        ChainNode<T>* curr = header->link;
        while (curr != header) {
            ChainNode<T>* nextNode = curr->link;
            delete curr;
            curr = nextNode;
        }
        header->link = header;
    }

    ~Chain() {
        clearDataNodes();
        delete header;
        header = nullptr;
    }

    void push_back(const T& d) {
        ChainNode<T>* last = header;
        while (last->link != header) {
            last = last->link;
        }
        last->link = new ChainNode<T>(d, header);
    }

    iterator Begin() const {
        return iterator(header->link);
    }

    iterator End() const {
        return iterator(header);
    }
};

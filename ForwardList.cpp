#include <iostream>
using namespace std;

template<typename T>
struct Node {
    T data;
    Node* next;

    Node(T data_) : data(data_), next(nullptr) {}
};

template<typename T>
class List {
private:
    Node<T>* head;
public:
    List() : head(nullptr) {}

    T front(){
        if (!head) {
            throw out_of_range("Lista vacía");
        }
        return head->data;
    }
    T back(){
        if (!head) {
            throw out_of_range("Lista vacía");
        }
        Node<T>* temp = head;
        while (temp->next){
            
        } 
        return temp->data;
    }
    void push_front(T dat){
        Node<T>* nuevo = new Node<T>(dat);
        nuevo->next = head;
        head = nuevo;
    }

    void push_back(T dat){
        Node<T>* nuevo = new Node<T>(dat);
        if (!head) {
            head = nuevo;
            return;
        }
        Node<T>* temp = head;
        while (temp->next){
            temp = temp->next;
        } 
        temp->next = nuevo;
    }

    T pop_front(){
        if (!head)
        {
            throw std::out_of_range("Lista vacía");
        }
        
        Node<T>* temp = head;
        head = temp->next;
        T valor = temp->data;
        delete temp;
        return valor;
    }

    T pop_back(){
        if (!head)
        {
            throw std::out_of_range("Lista vacía");
        }
        if (!head->next) { 
            T valor = head->data;
            delete head;
            head = nullptr;
            return valor;
        }
        Node<T>* temp = head;
        while (temp->next->next){
            temp = temp->next;
        } 
        T valor = temp->next->data;
        delete temp->next;
        temp->next = nullptr;
        return valor;
    }

    T operator[](int i){
        Node<T>* temp = head;
        while (i-- && temp)
        {
            temp = temp->next;
        }
        if (!temp)
        {
            throw out_of_range("Índice inválido")
        }
        return temp->data;
    }

    bool empty(){
        if (!head)
        {
            return true;
        }
        return false;
    }

    int size(){
        int i = 0;
        Node<T>* temp = head;
        while (temp)
        {
            i++;
            temp = temp->next;
        }
        return i;
    }
    void clear(){
        Node<T>* temp = head;
        while (temp) {
            Node<T>* next = temp->next;
            delete temp;
            temp = next;
        }
        head = nullptr;
    }
    Node<T>* split(Node<T>* head) {
        Node<T>* slow = head;
        Node<T>* fast = head->next;

        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
        }

        Node<T>* second = slow->next;
        slow->next = nullptr;
        return second;
    }

    Node<T>* merge(Node<T>* first, Node<T>* second) {
        if (!first) {
            return second;
        }
        if (!second) {
            return first;
        }

        if (first->data <= second->data) {
            first->next = merge(first->next, second);
            return first;
        } else {
            second->next = merge(first, second->next);
            return second;
        }
    }
    Node<T>* mergeSort(Node<T>* head) {
        if (!head || !head->next) return head;
        Node<T>* second = split(head);
        head = mergeSort(head);
        second = mergeSort(second);
        return merge(head, second);
    }

    void sort() {
        head = mergeSort(head);
    }

    void reverse(){
        Node<T>* ant = nullptr;
        Node<T>* act = head;
        while (act) {
            Node<T>* next = act->next;
            act->next = ant;
            ant = act;
            act = next;
        }
        head = ant;
    }

};


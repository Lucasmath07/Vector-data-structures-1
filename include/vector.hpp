#ifndef _VECTOR_HPP_
#define _VECTOR_HPP_

#include <algorithm>        // std::copy, std::equal, std::fill
#include <cassert>          // assert()
#include <cstddef>          // std::size_t
#include <initializer_list> // std::initializer_list
#include <iostream>         // std::cout, std::endl
#include <iterator> // std::advance, std::begin(), std::end(), std::ostream_iterator
#include <limits> // std::numeric_limits<T>
#include <memory> // std::unique_ptr

/// Sequence container namespace.
namespace sc {
/// This class implements the ADT list with dynamic array.
/*!
 * sc::vector is a sequence container that encapsulates dynamic size arrays.
 *
 * The elements are stored contiguously, which means that elements can
 * be accessed not only through iterators, but also using offsets to
 * regular pointers to elements.
 * This means that a pointer to an element of a vector may be passed to
 * any function that expects a pointer to an element of an array.
 *
 * \tparam T The type of the elements.
 */
template <typename T> class vector {
  //=== Aliases
public:
  using size_type = unsigned long;   //!< The size type.
  using value_type = T;              //!< The value type.
  using pointer = value_type *;      //!< Pointer to a value in the container.
  using reference = value_type &;    //!< Reference to a value in the container.
  using const_reference = const T &; //!< Const ref to a value in the container.

  //!< The iterator, instantiated from a template class.
  class iterator {
  public:
    using iterator_category = std::forward_iterator_tag;

    using value_type = T;
    using difference_type = std::ptrdiff_t; //diferença de ponteiros
    using pointer = T*;
    using reference = T&;
    using const_reference = const T&;

    iterator(pointer ptr = nullptr) : m_ptr(ptr) {}
    ~iterator() = default;

    iterator& operator=(const iterator& rhs) = default;

    reference operator*(){return *m_ptr;}

    iterator& operator++(){
      ++m_ptr;
      return *this;
    }
    iterator operator++(int){
      iterator temp{*this};
      m_ptr++;
      return temp;
    
    }

    iterator& operator--() {
      --m_ptr;
      return *this;
    }

    iterator operator--(int) {
      iterator temp{ *this };
      m_ptr--;
      return temp;
    }
    //permite comparação
    bool operator==(const iterator rhs){
      return m_ptr == rhs.m_ptr;
    }
    //permite comparação
    bool operator!=(const iterator rhs){
      return m_ptr != rhs.m_ptr;
    }
    //permite it + 5
    iterator operator+(difference_type n) const {
      return iterator(m_ptr + n);
    }
    //permite it-2
    iterator operator-(difference_type n) const {
      return iterator(m_ptr - n);
    }

    private:
      pointer m_ptr; 
    
  };

  //!< The const_iterator, instantiated from a template class.
  class const_iterator {};

  //=== [I] SPECIAL MEMBERS (6 OF THEM)
  //cpnstrutor
  explicit vector(size_type cp = 0) : m_end(0), m_capacity(cp) { //inicia com tamanho 0 por padrao
    if(cp > 0){ //se o tamanho for maior que zero, então aloque memoria
      m_storage = new T[m_capacity]; //aloca mais espaço
    } else{
      m_storage = nullptr; //não aloca nada
    }

  }
  //destrutor
  virtual ~vector() { //deleta toda a memoria alocada
    delete[] m_storage;
  }
  //construtor de copia completa
  vector(const vector &other) : m_end(other.m_end), m_capacity(other.m_capacity) {
    m_storage = new T[m_capacity]; //aloca memoria com o tamanho do outro vector

    std::copy(other.m_storage, other.m_storage + other.m_end, m_storage); //copia os elementos do outro para o this
  };
  vector(const std::initializer_list<T> &il) {}
  template <typename InputItr> vector(InputItr, InputItr);

  vector &operator=(const vector &);

  //=== [II] ITERATORS
  iterator begin(){
    return iterator(m_storage);
  }
  iterator end(){
    return iterator(m_storage + m_end);
  }
  const_iterator cbegin() const;
  const_iterator cend() const;

  // [III] Capacity
  [[nodiscard]] size_type size() const;
  [[nodiscard]] size_type capacity() const;
  [[nodiscard]] bool empty() const;

  // [IV] Modifiers
  void clear();
  void push_front(const_reference);
  void push_back(const_reference);
  void pop_back();
  void pop_front();

  iterator insert(iterator pos, const_reference value);
  iterator insert(const_iterator pos, const_reference value);

  template <typename InputItr>
  iterator insert(iterator pos, InputItr first, InputItr last);
  template <typename InputItr>
  iterator insert(const_iterator pos, InputItr first, InputItr last);

  iterator insert(iterator pos, const std::initializer_list<value_type> &ilist);
  iterator insert(const_iterator pos,
                  const std::initializer_list<value_type> &ilist);

  void reserve(size_type);
  void shrink_to_fit();

  void assign(size_type count, const_reference value);
  void assign(const std::initializer_list<T> &ilist);
  template <typename InputItr> void assign(InputItr first, InputItr last);

  iterator erase(iterator first, iterator last);
  iterator erase(const_iterator first, const_iterator last);

  iterator erase(const_iterator pos);
  iterator erase(iterator pos);

  // [V] Element access
  const_reference back() const;
  const_reference front() const;
  reference back();
  reference front();
  const_reference operator[](size_type idx) const {}
  reference operator[](size_type idx) {};
  const_reference at(size_type) const;
  reference at(size_type);
  pointer data();
  const_reference data() const;

  // [VII] Friend functions.
  friend std::ostream &operator<<(std::ostream &os, const vector<T> &vec) {
    // O que eu quero imprimir???
    os << "{ ";
    for (auto i{0U}; i < vec.m_capacity; ++i) {
      if (i == vec.m_end) {
        os << "| ";
      }
      os << vec.m_storage[i] << " ";
    }
    os << "}, m_end=" << vec.m_end << ", m_capacity=" << vec.m_capacity;
    return os;
  }

  friend void swap(vector<T> &first, vector<T> &second) noexcept {
    // enable ADL
    using std::swap;

    // Swap each member of the class.
    swap(first.m_end, second.m_end);
    swap(first.m_capacity, second.m_capacity);
    swap(first.m_storage, second.m_storage);
  }

private:
  [[nodiscard]] bool full() const;

  size_type m_end;      //!< The list's current size.
  size_type m_capacity; //!< The list's storage capacity.
  T *m_storage;         //!< The list's data storage area.
};

// [VI] Operators
template <typename T> bool operator==(const vector<T> &, const vector<T> &);
template <typename T> bool operator!=(const vector<T> &, const vector<T> &);

} // namespace sc.

#endif

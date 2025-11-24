#ifndef _VECTOR_HPP_
#define _VECTOR_HPP_

#include <algorithm>         // std::copy, std::equal, std::fill
#include <cassert>           // assert()
#include <cstddef>           // std::size_t
#include <iostream>          // std::cout, std::endl
#include <iterator>          // std::advance, std::begin(), std::end(), std::ostream_iterator
#include <limits>            // std::numeric_limits<T>
#include <memory>            // std::unique_ptr
#include <initializer_list>  // std::initializer_list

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
template <typename T>
class vector {
  //=== Aliases
public:
  using size_type = unsigned long;            //!< The size type.
  using value_type = T;                       //!< The value type.
  using pointer = value_type*;                //!< Pointer to a value in the container.
  using const_pointer = const value_type*;    //!< Const pointer
  using reference = value_type&;              //!< Reference to a value in the container.
  using const_reference = const value_type&;  //!< Const ref to a value in the container.

  //!< The iterator, instantiated from a template class.
  /**
   * @class iterator
   * @brief Implementa um iterador de acesso aleatório para elementos do tipo T.
   *
   * Esta classe permite percorrer, acessar e manipular elementos de um container
   * de forma semelhante a ponteiros.
   */
  class iterator {
  public:
    /// Categoria do iterador (acesso aleatório)
    using iterator_category = std::random_access_iterator_tag;

    /// Tipo do valor apontado pelo iterador
    using value_type = T;
    /// Tipo da diferença entre dois iteradores
    using difference_type = std::ptrdiff_t;
    /// Tipo ponteiro para o valor
    using pointer = T*;
    /// Tipo referência para o valor
    using reference = T&;
    /// Tipo referência constante para o valor
    using const_reference = const T&;

    /**
     * @brief Construtor do iterador
     * @param ptr Ponteiro inicial (default nullptr)
     */
    iterator(pointer ptr = nullptr) : m_ptr(ptr) {}

    /// Destrutor padrão
    ~iterator() = default;

    /**
     * @brief Operador de acesso a membros
     * @return Ponteiro para o elemento atual
     */
    pointer operator->() { 
      return m_ptr; 
    }

    /// Operador de atribuição padrão
    iterator& operator=(const iterator& rhs) = default;

    /**
     * @brief Operador de desreferência
     * @return Referência para o elemento atual
     */
    reference operator*() { 
      return *m_ptr; 
    }

    /**
     * @brief Avança o iterador n posições
     * @param n Número de posições
     * @return Referência ao próprio iterador
     */
    iterator& operator+=(difference_type n) {
      m_ptr += n;
      return *this;
    }

    /**
     * @brief Retrocede o iterador n posições
     * @param n Número de posições
     * @return Referência ao próprio iterador
     */
    iterator& operator-=(difference_type n) {
      m_ptr -= n;
      return *this;
    }

    /// Operador de pré-incremento (++it)
    iterator& operator++() {
      ++m_ptr;
      return *this;
    }

    /// Operador de pós-incremento (it++)
    iterator operator++(int) {
      iterator temp{ *this };
      m_ptr++;
      return temp;
    }

    /// Operador de pré-decremento (--it)
    iterator& operator--() {
      --m_ptr;
      return *this;
    }

    /// Operador de pós-decremento (it--)
    iterator operator--(int) {
      iterator temp{ *this };
      m_ptr--;
      return temp;
    }

    /**
     * @brief Verifica igualdade entre iteradores
     * @param rhs Iterador a ser comparado
     * @return true se os iteradores apontarem para o mesmo elemento
     */
    bool operator==(const iterator rhs) const { 
      return m_ptr == rhs.m_ptr; 
    }

    /**
     * @brief Verifica desigualdade entre iteradores
     * @param rhs Iterador a ser comparado
     * @return true se os iteradores apontarem para elementos diferentes
     */
    bool operator!=(const iterator rhs) const { 
      return m_ptr != rhs.m_ptr; 
    }

    /**
     * @brief Avança o iterador n posições e retorna um novo iterador
     * @param n Número de posições
     * @return Novo iterador avançado
     */
    iterator operator+(difference_type n) const { 
      return iterator(m_ptr + n); 
    }

    /**
     * @brief Retrocede o iterador n posições e retorna um novo iterador
     * @param n Número de posições
     * @return Novo iterador retrocedido
     */
    iterator operator-(difference_type n) const { 
      return iterator(m_ptr - n); 
    }

    /**
     * @brief Retorna a diferença entre dois iteradores
     * @param rhs Iterador a ser subtraído
     * @return Número de posições de diferença
     */
    difference_type operator-(const iterator& rhs) { 
      return m_ptr - rhs.m_ptr; 
    }

    /// Operador de comparação menor que
    bool operator<(const iterator& rhs) const { 
      return m_ptr < rhs.m_ptr; 
    }

    /// Operador de comparação maior que
    bool operator>(const iterator& rhs) const { 
      return m_ptr > rhs.m_ptr; 
    }

    /// Operador de comparação menor ou igual
    bool operator<=(const iterator& rhs) const { 
      return m_ptr <= rhs.m_ptr; 
    }

    /// Operador de comparação maior ou igual
    bool operator>=(const iterator& rhs) const { 
      return m_ptr >= rhs.m_ptr; 
    }

    /**
     * @brief Soma n posições a um iterador
     * @param n Número de posições
     * @param it Iterador a ser avançado
     * @return Novo iterador avançado
     */
    friend iterator operator+(typename iterator::difference_type n, iterator it) { return it + n; }

  private:
    /// Ponteiro interno para o elemento atual
    pointer m_ptr;
  };

  /**
   * @class const_iterator
   * @brief Implementa um iterador constante de acesso aleatório para elementos do tipo T.
   *
   * Esta classe permite percorrer e acessar elementos de um container sem permitir
   * modificações nos valores apontados.
   */
  class const_iterator {
  public:
    /// Categoria do iterador (acesso aleatório)
    using iterator_category = std::random_access_iterator_tag;

    /// Tipo do valor apontado pelo iterador
    using value_type = T;
    /// Tipo da diferença entre dois iteradores
    using difference_type = std::ptrdiff_t;
    /// Tipo ponteiro constante para o valor
    using pointer = const T*;
    /// Tipo referência constante para o valor
    using reference = const T&;

    /**
     * @brief Construtor do iterador constante
     * @param ptr Ponteiro inicial (default nullptr)
     */
    const_iterator(pointer ptr = nullptr) : m_ptr(ptr) {}

    /// Destrutor padrão
    ~const_iterator() = default;

    /**
     * @brief Operador de acesso a membros
     * @return Ponteiro constante para o elemento atual
     */
    pointer operator->() const { 
      return m_ptr; 
    }

    /// Operador de atribuição padrão
    const_iterator& operator=(const const_iterator& rhs) = default;

    /**
     * @brief Operador de desreferência constante
     * @return Referência constante para o elemento atual
     */
    reference operator*() const { 
      return *m_ptr; 
    }

    /**
     * @brief Avança o iterador n posições
     * @param n Número de posições
     * @return Referência ao próprio iterador constante
     */
    const_iterator& operator+=(difference_type n) {
      m_ptr += n;
      return *this;
    }

    /**
     * @brief Retrocede o iterador n posições
     * @param n Número de posições
     * @return Referência ao próprio iterador constante
     */
    const_iterator& operator-=(difference_type n) {
      m_ptr -= n;
      return *this;
    }

    /// Operador de pré-incremento (++it)
    const_iterator& operator++() {
      ++m_ptr;
      return *this;
    }

    /// Operador de pós-incremento (it++)
    const_iterator operator++(int) {
      const_iterator temp{ *this };
      m_ptr++;
      return temp;
    }

    /// Operador de pré-decremento (--it)
    const_iterator& operator--() {
      --m_ptr;
      return *this;
    }

    /// Operador de pós-decremento (it--)
    const_iterator operator--(int) {
      const_iterator temp{ *this };
      m_ptr--;
      return temp;
    }

    /**
     * @brief Verifica igualdade entre iteradores constantes
     * @param rhs Iterador a ser comparado
     * @return true se os iteradores apontarem para o mesmo elemento
     */
    bool operator==(const const_iterator rhs) const { 
      return m_ptr == rhs.m_ptr; 
    }

    /**
     * @brief Verifica desigualdade entre iteradores constantes
     * @param rhs Iterador a ser comparado
     * @return true se os iteradores apontarem para elementos diferentes
     */
    bool operator!=(const const_iterator rhs) const { 
      return m_ptr != rhs.m_ptr; 
    }

    /**
     * @brief Avança o iterador n posições e retorna um novo iterador constante
     * @param n Número de posições
     * @return Novo iterador constante avançado
     */
    const_iterator operator+(difference_type n) const { 
      return const_iterator(m_ptr + n); 
    }

    /**
     * @brief Retrocede o iterador n posições e retorna um novo iterador constante
     * @param n Número de posições
     * @return Novo iterador constante retrocedido
     */
    const_iterator operator-(difference_type n) const { 
      return const_iterator(m_ptr - n); 
    }

    /// Operador de comparação menor que
    bool operator<(const const_iterator& rhs) const { 
      return m_ptr < rhs.m_ptr; 
    }

    /// Operador de comparação maior que
    bool operator>(const const_iterator& rhs) const { 
      return m_ptr > rhs.m_ptr; 
    }

    /// Operador de comparação menor ou igual
    bool operator<=(const const_iterator& rhs) const { 
      return m_ptr <= rhs.m_ptr; 
    }

    /// Operador de comparação maior ou igual
    bool operator>=(const const_iterator& rhs) const { 
      return m_ptr >= rhs.m_ptr; 
    }

  private:
    /// Ponteiro constante interno para o elemento atual
    pointer m_ptr;
  };

  //========== [I] SPECIAL MEMBERS (6 OF THEM)

  // CONSTRUCTORS AND DESTRUCTOR ---------------------------------

  /**
   * @brief Construtor da classe vector.
   *
   * Inicializa um vetor com capacidade especificada.
   * Se a capacidade for maior que zero, aloca memória para armazenar os elementos.
   * Caso contrário, o ponteiro de armazenamento é inicializado como nullptr.
   *
   * @param cp Capacidade inicial do vetor (default 0)
   */
  explicit vector(size_type cp = 0) : m_end(0), m_capacity(cp) {
    if (cp > 0) {
      m_storage = std::make_unique<T[]>(m_capacity);
    } else {
      m_storage = nullptr;
    }
  }

  /**
   * @brief Destrutor da classe vector.
   *
   * Libera automaticamente a memória alocada pelo vetor.
   */
  ~vector() = default;

  // COPY CONSTRUCTOR AND ASSIGNMENT OPERATOR ----------------------

  /**
   * @brief Construtor de cópia da classe vector.
   *
   * Cria um novo vetor como uma cópia profunda de outro vetor.
   * Todos os elementos do vetor original são copiados para o novo vetor.
   *
   * @param other Vetor a ser copiado
   */
  vector(const vector& other) : m_end(other.m_end), m_capacity(other.m_capacity) {
    if (m_capacity > 0) {
      m_storage = std::make_unique<T[]>(m_capacity);
      for (size_type i = 0; i < m_end; ++i) {
        m_storage[i] = other.m_storage[i];
      }
    } else {
      m_storage = nullptr;
    }
  }

  // LIST INITIALIZER CONSTRUCTOR ------------------------------------

  /**
   * @brief Construtor de cópia da classe vector.
   *
   * Cria um novo vetor como uma cópia profunda de outro vetor.
   * Todos os elementos do vetor original são copiados para o novo vetor.
   *
   * @param other Vetor a ser copiado
   */
  vector(const vector& other) : m_end(other.m_end), m_capacity(other.m_capacity) {
    if (m_capacity > 0) {
      m_storage = std::make_unique<T[]>(m_capacity);
      for (size_type i = 0; i < m_end; ++i) {
        m_storage[i] = other.m_storage[i];
      }
    } else {
      m_storage = nullptr;
    }
  }

  // RANGE CONSTRUCTOR ---------------------------------------------

  /**
   * @brief Construtor a partir de um intervalo de elementos.
   *
   * Inicializa o vetor copiando todos os elementos do intervalo [first, last).
   * A capacidade do vetor será ajustada para o tamanho do intervalo.
   *
   * @tparam InputItr Tipo do iterador de entrada
   * @param first Iterador para o primeiro elemento do intervalo
   * @param last Iterador para o elemento logo após o último do intervalo
   */
  template <typename InputItr>
  vector(InputItr first, InputItr last) {
    size_type VecLength = std::distance(first, last);

    m_end = VecLength;
    m_capacity = m_end;

    if (VecLength > 0) {
      m_storage = std::make_unique<T[]>(VecLength);

      size_type i = 0;
      for (auto it = first; it != last; ++it, ++i) {
        m_storage[i] = *it;  // copia elemento a elemento
      }
    } else {
      m_storage = nullptr;
    }
  }

  // ASSIGNMENT OPERATOR ------------------------------------------

  /**
   * @brief Operador de atribuição da classe vector.
   *
   * Substitui o conteúdo do vetor atual pelo conteúdo de outro vetor.
   * Se a capacidade atual for suficiente, copia os elementos diretamente.
   * Caso contrário, realoca memória e realiza a cópia completa dos elementos.
   *
   * @param other Vetor a ser copiado
   * @return Referência ao próprio vetor após a atribuição
   */
  vector& operator=(const vector& other) {
    if (this != &other) {
      if (other.m_end <= m_capacity) {
        // Capacidade suficiente, apenas copia os elementos
        for (size_type i = 0; i < other.m_end; ++i) {
          m_storage[i] = other.m_storage[i];
        }
        m_end = other.m_end;
      } else {
        // Capacidade insuficiente, realoca memória
        m_storage = nullptr;
        m_capacity = other.m_capacity;
        m_end = other.m_end;
        if (m_capacity > 0) {
          m_storage = std::make_unique<T[]>(m_capacity);
          for (size_type i = 0; i < m_end; ++i) {
            m_storage[i] = other.m_storage[i];
          }
        }
      }
    }
    return *this;
  }

  //========== [II] ITERATORS

  // BEGIN AND END METHODS --------------------------------------

  /**
   * @brief Retorna um iterador para o primeiro elemento do vetor.
   * @return Iterador para o primeiro elemento
   */
  iterator begin() { 
    return iterator(m_storage.get()); 
  }

  /**
   * @brief Retorna um iterador para a posição após o último elemento do vetor.
   * @return Iterador para a posição final
   */
  iterator end() { 
    return iterator(m_storage.get() + m_end); 
  }

  /**
   * @brief Retorna um iterador constante para o primeiro elemento do vetor.
   * @return Iterador constante para o primeiro elemento
   */
  const_iterator begin() const { 
    return const_iterator(m_storage.get()); 
  }

  /**
   * @brief Retorna um iterador constante para a posição após o último elemento do vetor.
   * @return Iterador constante para a posição final
   */
  const_iterator end() const { 
    return const_iterator(m_storage.get() + m_end); 
  }

  /**
   * @brief Retorna um iterador constante para o primeiro elemento do vetor (const version
   * explícita).
   * @return Iterador constante para o primeiro elemento
   */
  const_iterator cbegin() const { 
    return const_iterator(m_storage.get()); 
  }

  /**
   * @brief Retorna um iterador constante para a posição após o último elemento do vetor (const
   * version explícita).
   * @return Iterador constante para a posição final
   */
  const_iterator cend() const {
     return const_iterator(m_storage.get() + m_end); 
  }

  /**
   * @brief Retorna um iterador constante para o primeiro elemento do vetor (não-const version
   * explícita).
   * @return Iterador constante para o primeiro elemento
   */
  const_iterator cbegin() { 
    return const_iterator(m_storage.get()); 
  }

  /**
   * @brief Retorna um iterador constante para a posição após o último elemento do vetor (não-const
   * version explícita).
   * @return Iterador constante para a posição final
   */
  const_iterator cend() { 
    return const_iterator(m_storage.get() + m_end); 
  }

  //========== [III] Capacity

  // SIZE, CAPACITY, AND EMPTY METHODS ----------------------------

  /**
   * @brief Retorna o número de elementos atualmente armazenados no vetor.
   *
   * @return Número de elementos no vetor
   */
  [[nodiscard]] size_type size() const {
    return m_end;  // retorna o m_end que marca o final da lista
  }

  /**
   * @brief Retorna a capacidade total do vetor.
   *
   * @return Capacidade máxima antes de ser necessário realocar memória
   */
  [[nodiscard]] size_type capacity() const { 
    return m_capacity; 
  }

  /**
   * @brief Verifica se o vetor está vazio.
   *
   * @return true se não houver elementos no vetor, false caso contrário
   */
  [[nodiscard]] bool empty() const {
    if (m_end == 0) {
      return true;
    } else {
      return false;  // se nao tiver vazio
    }
  }

  //========== [IV] Modifiers

  // CLEAR METHOD ---------------------------------------------

  /**
   * @brief Remove todos os elementos do vetor.
   *
   * Zera o tamanho do vetor, mas não libera a memória alocada.
   */
  void clear() {
    m_end = 0;  // reseta o vetor
  }

  // PUSH METHODS -----------------------------------------------

  /**
   * @brief Adiciona um elemento no início do vetor.
   *
   * Se a capacidade atual for insuficiente, dobra a capacidade do vetor.
   * Em seguida, move todos os elementos existentes uma posição para a direita
   * e insere o novo elemento na posição 0.
   *
   * @param value Elemento a ser inserido
   */
  void push_front(const_reference value) {
    if (m_end == m_capacity) {
      size_t new_capacity;
      if (m_capacity == 0) {
        new_capacity = 1;
      } else {
        new_capacity = m_capacity * 2;  // dobramos a capacidade
      }
      reserve(new_capacity);
    }

    for (size_t i = m_end; i > 0; --i) {
      m_storage[i] = m_storage[i - 1];  //
    }

    m_storage[0] = value;
    m_end++;
  }

  /**
   * @brief Adiciona um elemento no final do vetor.
   *
   * Se a capacidade atual for insuficiente, dobra a capacidade do vetor.
   * Em seguida, insere o elemento na posição final e incrementa o tamanho.
   *
   * @param value Elemento a ser inserido
   */
  void push_back(const_reference value) {
    if (m_end == m_capacity) {
      size_t new_cap;
      if (m_capacity == 0) {
        new_cap = 1;
      } else {
        new_cap = m_capacity * 2;  // o projeto pede para dobrar a capacidade todas as vezes que o
                                   // limite for atingido
      }
      reserve(new_cap);
    }
    m_storage[m_end] = value;
    m_end++;
  }

  // POP METHODS -----------------------------------------------

  /**
   * @brief Remove o último elemento do vetor.
   *
   * Decrementa o tamanho do vetor se ele não estiver vazio.
   */
  void pop_back() {
    if (m_end > 0) {
      m_end--;
    }
  }

  /**
   * @brief Remove o primeiro elemento do vetor.
   *
   * Se o vetor não estiver vazio, desloca todos os elementos uma posição à esquerda,
   * sobrescrevendo o primeiro elemento, e decrementa o tamanho.
   */
  void pop_front() {
    if (m_end > 0) {
      std::copy(
        m_storage + 1, m_storage + m_end, m_storage);  // copia todo mundo para cima do primeiro
      m_end--;
    }
  }

  // INSERT METHODS ---------------------------------------------

  /**
   * @brief Insere um elemento na posição especificada pelo iterador.
   *
   * Realoca o vetor se necessário, move os elementos à direita da posição
   * e insere o novo elemento.
   *
   * @param pos Iterador indicando a posição de inserção
   * @param value Valor a ser inserido
   * @return Iterador para o elemento inserido
   */
  iterator insert(iterator pos, const_reference value) {
    size_type idx = std::distance(begin(), pos);

    if (m_capacity == 0) {
      reserve(1);
    } else if (m_end == m_capacity) {
      reserve(m_capacity * 2);
    }

    // muda os elementos para a direita
    for (size_type it = m_end; it > idx; --it) {
      m_storage[it] = m_storage[it - 1];
    }

    // novo valor
    m_storage[idx] = value;
    m_end++;

    return begin() + idx;
  }

  /**
   * @brief Insere um elemento na posição especificada por um iterador constante.
   *
   * Realoca o vetor se necessário, move os elementos e insere o novo elemento.
   *
   * @param pos Iterador constante indicando a posição de inserção
   * @param value Valor a ser inserido
   * @return Iterador para o elemento inserido
   */
  iterator insert(const_iterator pos, const_reference value) {
    size_type idx = std::distance(cbegin(), pos);

    // realocação
    if (m_capacity == 0) {
      reserve(1);
    } else if (m_end == m_capacity) {
      reserve(m_capacity * 2);
      // pos fica inválido, então recalculamos
      pos = cbegin() + idx;
    }

    for (size_type i = m_end; i > idx; --i) {
      m_storage[i] = m_storage[i - 1];
    }

    m_storage[idx] = value;
    ++m_end;

    return begin() + idx;
  }

  /**
   * @brief Insere um intervalo de elementos na posição especificada pelo iterador.
   *
   * Realoca o vetor se necessário e copia cada elemento do intervalo para a posição correta.
   *
   * @tparam InputItr Tipo do iterador de entrada
   * @param pos Iterador indicando a posição de inserção
   * @param first Iterador para o primeiro elemento do intervalo
   * @param last Iterador para o elemento logo após o último do intervalo
   * @return Iterador para o primeiro elemento inserido
   */
  template <typename InputItr>
  iterator insert(iterator pos, InputItr first, InputItr last) {
    size_type idx = std::distance(begin(), pos);
    size_type length = std::distance(first, last);

    // reserva o espaço necessário
    if (m_end + length > m_capacity) {
      size_type new_capacity = m_capacity == 0 ? length : m_capacity * 2;
      if (new_capacity < m_end + length) {
        new_capacity = m_end + length;
      }
      reserve(new_capacity);
    }

    for (size_type i = m_end + length; i > idx + length; --i) {
      m_storage[i - 1] = m_storage[i - 1 - length];
    }

    // copia
    for (size_type i = 0; i < length; ++i, ++first) {
      m_storage[idx + i] = *first;
    }

    m_end += length;

    return begin() + idx;
  }

  /**
   * @brief Insere um intervalo de elementos na posição especificada por um iterador constante.
   *
   * Realoca o vetor se necessário e copia cada elemento do intervalo.
   *
   * @tparam InputItr Tipo do iterador de entrada
   * @param pos Iterador constante indicando a posição de inserção
   * @param first Iterador para o primeiro elemento do intervalo
   * @param last Iterador para o elemento logo após o último do intervalo
   * @return Iterador para o primeiro elemento inserido
   */
  template <typename InputItr>
  iterator insert(const_iterator pos, InputItr first, InputItr last) {
    size_type idx = std::distance(cbegin(), pos);
    size_type len = std::distance(first, last);

    size_type required = m_end + len;
    size_type new_capacity = m_capacity;

    if (new_capacity == 0) {
      new_capacity = 1;
    }
    while (required > new_capacity) {
      new_capacity *= 2;
    }

    if (new_capacity != m_capacity) {
      reserve(new_capacity);
    }

    for (size_type i = m_end + len - 1; i >= idx + len; --i) {
      m_storage[i] = m_storage[i - len];
    }

    for (size_type i = 0; i < len; ++i) {
      m_storage[idx + i] = *first;
      ++first;
    }

    m_end += len;

    return begin() + idx;
  }

  /**
   * @brief Insere elementos de um initializer_list na posição especificada pelo iterador.
   *
   * Realoca o vetor se necessário e copia os elementos do initializer_list.
   *
   * @param pos Iterador indicando a posição de inserção
   * @param ilist Lista de inicialização contendo os elementos a serem inseridos
   * @return Iterador para o primeiro elemento inserido
   */
  iterator insert(iterator pos, const std::initializer_list<value_type>& ilist) {
    size_type idx = std::distance(begin(), pos);
    size_type len = ilist.size();

    size_type required = m_end + len;
    size_type new_capacity = m_capacity;

    if (new_capacity == 0) {
      new_capacity = 1;
    }
    while (required > new_capacity) {
      new_capacity *= 2;
    }

    if (new_capacity != m_capacity) {
      reserve(new_capacity);
    }

    for (size_type i = m_end + len - 1; i >= idx + len; --i) {
      m_storage[i] = m_storage[i - len];
    }

    // copia de initializer_list
    size_type p = idx;
    for (const auto& val : ilist) {
      m_storage[p++] = val;
    }

    m_end += len;

    return begin() + idx;
  }

  /**
   * @brief Insere elementos de um initializer_list na posição especificada por um iterador
   * constante.
   *
   * Realoca o vetor se necessário e copia os elementos do initializer_list.
   *
   * @param pos Iterador constante indicando a posição de inserção
   * @param ilist Lista de inicialização contendo os elementos a serem inseridos
   * @return Iterador para o primeiro elemento inserido
   */
  iterator insert(const_iterator pos, const std::initializer_list<value_type>& ilist) {
    size_type idx = std::distance(cbegin(), pos);
    size_type len = ilist.size();

    size_type required = m_end + len;
    size_type new_capacity = m_capacity;

    if (new_capacity == 0) {
      new_capacity = 1;
    }
    while (required > new_capacity) {
      new_capacity *= 2;
    }

    if (new_capacity != m_capacity) {
      reserve(new_capacity);
    }

    for (size_type i = m_end + len - 1; i >= idx + len; --i) {
      m_storage[i] = m_storage[i - len];
    }

    size_type p = idx;
    for (const auto& val : ilist) {
      m_storage[p++] = val;
    }

    m_end += len;

    return begin() + idx;
  }

  // RESERVE METHOD ---------------------------------------------

  /**
   * @brief Reserva capacidade adicional para o vetor.
   *
   * Se a nova capacidade for maior que a capacidade atual, aloca um novo bloco de memória,
   * copia os elementos existentes para ele e atualiza o ponteiro interno e a capacidade.
   *
   * @param new_cap Nova capacidade desejada
   */
  void reserve(size_type new_cap) {
    if (new_cap > m_capacity) {
      // aloca um novo espaço na memoria
      std::unique_ptr<T[]> new_storage = std::make_unique<T[]>(new_cap);
      if (m_end > 0 && m_storage) {
        // copia os dados para o novo espaço
        std::copy(m_storage.get(), m_storage.get() + m_end, new_storage.get());
      }
      m_storage = std::move(new_storage);  // faz o m_storage apontar para o novo bloco
      m_capacity = new_cap;                // a capacidade recebe a nova capacidade
    }
  }

  // SHRINK_TO_FIT METHOD ---------------------------------------

  /**
   * @brief Ajusta a capacidade do vetor para se igualar ao seu tamanho atual.
   *
   * Se a capacidade for maior que o número de elementos armazenados, realoca memória
   * para ocupar apenas o espaço necessário. Caso o vetor esteja vazio, libera toda a memória.
   */
  void shrink_to_fit() {
    if (m_capacity > m_end) {
      if (m_end == 0) {
        m_storage = nullptr;
        m_capacity = 0;
        return;
      }
      std::unique_ptr<T[]> new_storage = std::make_unique<T[]>(m_end);
      std::copy(m_storage.get(), m_storage.get() + m_end, new_storage.get());
      m_storage = std::move(new_storage);
      m_capacity = m_end;
    }
  }

  // ASSIGN METHODS ---------------------------------------------

  /**
   * @brief Atribui múltiplos elementos com um mesmo valor ao vetor.
   *
   * Substitui o conteúdo atual do vetor, ajustando o tamanho e copiando
   * `count` vezes o valor `value`. Realoca memória se necessário.
   *
   * @param count Número de elementos a atribuir
   * @param value Valor a ser atribuído a cada elemento
   */
  void assign(size_type count, const_reference value) {
    if (count > m_capacity)
      reserve(count);
    std::fill(m_storage.get(), m_storage.get() + count, value);
    m_end = count;
  }

  /**
   * @brief Atribui elementos a partir de um intervalo definido por iteradores.
   *
   * Substitui o conteúdo do vetor pelos elementos do intervalo [first, last).
   * Realoca memória se necessário e ajusta o tamanho.
   *
   * @tparam InputIt Tipo do iterador de entrada
   * @param first Iterador para o primeiro elemento do intervalo
   * @param last Iterador para o elemento logo após o último do intervalo
   */
  template <typename InputIt>
  void assign(InputIt first, InputIt last) {
    size_type count = static_cast<size_type>(std::distance(first, last));
    if (count > m_capacity)
      reserve(count);
    std::copy(first, last, m_storage.get());
    m_end = count;
  }

  /**
   * @brief Atribui elementos a partir de um initializer_list.
   *
   * Substitui o conteúdo do vetor pelos elementos da lista de inicialização.
   * Realoca memória se necessário e ajusta o tamanho.
   *
   * @param ilist Lista de inicialização contendo os elementos a serem atribuídos
   */
  void assign(std::initializer_list<T> ilist) {
    if (ilist.size() > m_capacity)
      reserve(ilist.size());
    std::copy(ilist.begin(), ilist.end(), m_storage.get());
    m_end = ilist.size();
  }

  // ERASE METHODS ------------------------------------------

  /**
   * @brief Remove o elemento na posição especificada pelo iterador.
   *
   * Desloca os elementos à direita para preencher o espaço do elemento removido
   * e decrementa o tamanho do vetor.
   *
   * @param pos Iterador indicando o elemento a ser removido
   * @return Iterador para a posição do elemento que segue o removido
   */
  iterator erase(iterator pos) {
    if (pos == end())
      return pos;

    iterator next = pos + 1;

    for (iterator it = next; it != end(); ++it, ++pos) {
      *pos = *it;
    }

    m_end--;
    return pos;
  }

  /**
   * @brief Remove um intervalo de elementos especificado por dois iteradores.
   *
   * Desloca os elementos à direita do intervalo para preencher os espaços removidos
   * e ajusta o tamanho do vetor.
   *
   * @param first Iterador para o primeiro elemento do intervalo a ser removido
   * @param last Iterador para o elemento logo após o último do intervalo
   * @return Iterador para a posição do primeiro elemento após o intervalo removido
   */
  iterator erase(iterator first, iterator last) {
    if (first == last)
      return first;

    iterator it1 = first;
    iterator it2 = last;

    while (it2 != end()) {
      *it1 = *it2;
      ++it1;
      ++it2;
    }

    m_end -= std::distance(first, last);
    return first;
  }

  /**
   * @brief Remove o elemento na posição especificada por um iterador constante.
   *
   * Redireciona para a versão não-const de erase.
   *
   * @param pos Iterador constante indicando o elemento a ser removido
   * @return Iterador para a posição do elemento que segue o removido
   */
  iterator erase(const_iterator pos) { 
    return erase(begin() + (pos - cbegin())); 
  }

  /**
   * @brief Remove um intervalo de elementos especificado por iteradores constantes.
   *
   * Redireciona para a versão não-const de erase.
   *
   * @param first Iterador constante para o primeiro elemento do intervalo
   * @param last Iterador constante para o elemento logo após o último do intervalo
   * @return Iterador para a posição do primeiro elemento após o intervalo removido
   */
  iterator erase(const_iterator first, const_iterator last) {
    return erase(begin() + (first - cbegin()), begin() + (last - cbegin()));
  }

  //========== [V] Element access

  // FRONT METHODS ------------------------------------------------
  /**
   * @brief Retorna uma referência para o primeiro elemento do vetor.
   *
   * @return Referência para o primeiro elemento
   */
  reference front() { 
    return m_storage[0]; 
  }

  /**
   * @brief Retorna uma referência constante para o primeiro elemento do vetor.
   *
   * @return Referência constante para o primeiro elemento
   */
  const_reference front() const { 
    return m_storage[0]; 
  }

  // BACK METHODS -------------------------------------------------
  /**
   * @brief Retorna uma referência para o último elemento do vetor.
   *
   * @return Referência para o último elemento
   */
  reference back() { 
    return m_storage[m_end - 1]; 
  }

  /**
   * @brief Retorna uma referência constante para o último elemento do vetor.
   *
   * @return Referência constante para o último elemento
   */
  const_reference back() const { 
    return m_storage[m_end - 1]; 
  }

  // DATA METHODS -------------------------------------------------
  /**
   * @brief Retorna um ponteiro para os dados internos do vetor.
   *
   * @return Ponteiro para o início do array interno
   */
  pointer data() { 
    return m_storage.get(); 
  }

  /**
   * @brief Retorna um ponteiro constante para os dados internos do vetor.
   *
   * @return Ponteiro constante para o início do array interno
   */
  const_pointer data() const { 
    return m_storage.get(); 
  }

  // INDEXING OPERATORS AND AT() METHOD --------------------------
  /**
   * @brief Acesso a elemento por índice (const).
   *
   * Não realiza verificação de limites.
   *
   * @param idx Índice do elemento
   * @return Referência constante para o elemento no índice
   */
  const_reference operator[](size_type idx) const { 
    return m_storage[idx]; 
  }

  /**
   * @brief Acesso a elemento por índice.
   *
   * Não realiza verificação de limites.
   *
   * @param idx Índice do elemento
   * @return Referência para o elemento no índice
   */
  reference operator[](size_type idx) { return m_storage[idx]; }

  /**
   * @brief Acesso a elemento por índice com verificação de limites (const).
   *
   * Lança std::out_of_range se o índice for maior ou igual ao tamanho do vetor.
   *
   * @param idx Índice do elemento
   * @return Referência constante para o elemento no índice
   */
  const_reference at(size_type idx) const {
    if (idx >= m_end) {  // m_end é o tamanho
      throw std::out_of_range("indice fora do tamanho");
    }
    return m_storage[idx];
  }

  /**
   * @brief Acesso a elemento por índice com verificação de limites.
   *
   * Lança std::out_of_range se o índice for maior ou igual ao tamanho do vetor.
   *
   * @param idx Índice do elemento
   * @return Referência para o elemento no índice
   */
  reference at(size_type idx) {
    if (idx >= m_end) {  // m_end é o tamanho
      throw std::out_of_range("indice fora do tamanho");
    }
    return m_storage[idx];
  }

  // [VII] Friend functions.

  // STREAM OUTPUT OPERATOR --------------------------------------
  /**
   * @brief Operador de saída para streams (friend).
   *
   * Permite imprimir o vetor em um stream, mostrando os elementos,
   * a posição do final (m_end) e a capacidade (m_capacity).
   * O separador "|" indica a posição do tamanho atual do vetor.
   *
   * @param os Stream de saída
   * @param vec Vetor a ser impresso
   * @return Referência para o stream de saída
   */
  friend std::ostream& operator<<(std::ostream& os, const vector<T>& vec) {
    // O que eu quero imprimir???
    os << "{ ";
    for (auto i{ 0U }; i < vec.m_capacity; ++i) {
      if (i == vec.m_end) {
        os << "| ";
      }
      os << vec.m_storage[i] << " ";
    }
    os << "}, m_end=" << vec.m_end << ", m_capacity=" << vec.m_capacity;
    return os;
  }

  /**
   * @brief Função friend para trocar o conteúdo de dois vetores.
   *
   * Realiza a troca de cada membro da classe (m_end, m_capacity e m_storage).
   *
   * @param first Primeiro vetor
   * @param second Segundo vetor
   */
  friend void swap(vector<T>& first, vector<T>& second) noexcept {
    // enable ADL
    using std::swap;

    // Swap each member of the class.
    swap(first.m_end, second.m_end);
    swap(first.m_capacity, second.m_capacity);
    swap(first.m_storage, second.m_storage);
  }

private:
  [[nodiscard]] bool full() const;

  size_type m_end;                 //!< The list's current size.
  size_type m_capacity;            //!< The list's storage capacity.
  std::unique_ptr<T[]> m_storage;  //!< The list's data storage area.
};

// [VI] Operators

// EQUALITY OPERATORS ----------------------------------------
/**
 * @brief Operador de igualdade para dois vetores.
 *
 * Compara os vetores elemento a elemento. Retorna true se os vetores
 * tiverem o mesmo tamanho e todos os elementos forem iguais.
 *
 * @tparam T Tipo dos elementos do vetor
 * @param v1 Primeiro vetor
 * @param v2 Segundo vetor
 * @return true se os vetores forem iguais, false caso contrário
 */
template <typename T>
bool operator==(const vector<T>& v1, const vector<T>& v2) {
  if (v1.size() != v2.size())
    return false;

  auto it1 = v1.cbegin();
  auto it2 = v2.cbegin();
  while (it1 != v1.cend()) {
    if (!(*it1 == *it2))
      return false;
    ++it1;
    ++it2;
  }
  return true;
}

/**
 * @brief Operador de desigualdade para dois vetores.
 *
 * Compara os vetores elemento a elemento. Retorna true se os vetores
 * tiverem tamanhos diferentes ou algum elemento diferente.
 *
 * @tparam T Tipo dos elementos do vetor
 * @param v1 Primeiro vetor
 * @param v2 Segundo vetor
 * @return true se os vetores forem diferentes, false caso contrário
 */
template <typename T>
bool operator!=(const vector<T>& v1, const vector<T>& v2) {
  if (v1.size() != v2.size())
    return true;

  auto it1 = v1.cbegin();
  auto it2 = v2.cbegin();
  while (it1 != v1.cend()) {
    if (!(*it1 == *it2))
      return true;  // elementos diferentes
    ++it1;
    ++it2;
  }
  return false;
}

}  // namespace sc.

#endif
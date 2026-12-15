#ifndef LLIST_HPP
#define LLIST_HPP

#include <limits>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace abramov
{
  template< class T >
  struct Node
  {
    Node< T > *next;
    Node< T > *prev;
    Node< T > *spec;
    T data;
  };

  template< class T >
  struct LList
  {
    LList() noexcept;
    LList(const LList< T > &other);
    LList< T > &operator=(const LList< T > &) = delete;
    LList(LList< T > &&) = delete;
    LList< T > &operator=(LList< T > &&) = delete;
    ~LList() noexcept;
    void append(const T &data);
    void erase() noexcept;
    void link(const T &data1, const T &data2) noexcept;
    size_t size() const noexcept;
    char *serialize() const;
    static LList< T > deserialize(const char *buffer);
  private:
    Node< T > *head;
    Node< T > *tail;
    size_t size_;

    void clear(Node< T > *node) noexcept;
    void checkSpec() noexcept;
    uint32_t calcSpecNode(Node< T > *node) const noexcept;
    void linkNodes(uint32_t node1, uint32_t node2) noexcept;
  };

  template< class T >
  LList< T >::LList() noexcept:
    head(nullptr),
    tail(nullptr),
    size_(0)
  {}

  template< class T >
  LList< T >::LList(const LList< T > &other):
    LList()
  {
    Node< T > *node = other.head;
    while (node)
    {
      try
      {
        append(node->data);
      }
      catch (...)
      {
        clear(head);
        throw;
      }
      node = node->next;
    }
    node = other.head;
    Node< T > *curr = head;
    uint32_t curr_num = 0;
    while (node)
    {
      if (node->spec)
      {
        uint32_t num = other.calcSpecNode(node->spec);
        linkNodes(curr_num, num);
      }
      else
      {
        curr->spec = nullptr;
      }
      node = node->next;
      curr = curr->next;
      ++curr_num;
    }
  }

  template< class T >
  void LList< T >::clear(Node< T > *node) noexcept
  {
    while (node)
    {
      Node< T > *tmp = node->next;
      delete node;
      node = tmp;
    }
  }

  template< class T >
  LList< T >::~LList() noexcept
  {
    clear(head);
  }

  template< class T >
  void LList< T >::append(const T &data)
  {
    if (!head)
    {
      head = new Node< T >{ nullptr, nullptr, nullptr, data };
      tail = head;
      ++size_;
      return;
    }
    Node< T > *node = new Node< T >{ nullptr, tail, nullptr, data };
    tail->next = node;
    tail = node;
    ++size_;
  }

  template< class T >
  void LList< T >::erase() noexcept
  {
    if (!tail)
    {
      return;
    }
    if (!tail->prev)
    {
      delete tail;
      tail = nullptr;
      head = nullptr;
      --size_;
      return;
    }
    checkSpec();
    tail->prev->next = nullptr;
    Node< T > *node = tail->prev;
    delete tail;
    tail = node;
    --size_;
  }

  template< class T >
  void LList< T >::link(const T &data1, const T &data2) noexcept
  {
    Node< T > *node1 = head;
    while (node1)
    {
      if (node1->data == data1)
      {
        break;
      }
      node1 = node1->next;
    }
    if (!node1)
    {
      return;
    }
    Node< T > *node2 = head;
    while (node2)
    {
      if (node2->data == data2)
      {
        break;
      }
      node2 = node2->next;
    }
    if (!node2)
    {
      return;
    }
    node1->spec = node2;
  }

  template< class T >
  size_t LList< T >::size() const noexcept
  {
    return size_;
  }

  template< class T >
  void LList< T >::checkSpec() noexcept
  {
    Node< T > *node = head;
    while (node)
    {
      if (node->spec == tail)
      {
        node->spec = nullptr;
      }
      node = node->next;
    }
  }

  template< class T >
  uint32_t LList< T >::calcSpecNode(Node< T > *node) const noexcept
  {
    Node< T > *tmp = head;
    uint32_t num = 0;
    while (tmp != node && tmp)
    {
      ++num;
      tmp = tmp->next;
    }
    if (!tmp)
    {
      return std::numeric_limits< uint32_t >::max();
    }
    return num;
  }

  template< class T >
  void LList< T >::linkNodes(uint32_t node1, uint32_t node2) noexcept
  {
    Node< T > *node = head;
    Node< T > *n1 = nullptr;
    Node< T > *n2 = nullptr;
    uint32_t curr = 0;
    char ok = 0;

    while (node && ok < 2)
    {
      if (curr == node1)
      {
        n1 = node;
        ++ok;
      }
      if (curr == node2)
      {
        n2 = node;
        ++ok;
      }
      ++curr;
      node = node->next;
    }
    if (ok != 2)
    {
      return;
    }
    n1->spec = n2;
  }

  template< class T >
  char *LList< T >::serialize() const
  {
    const uint64_t buff_size = 8 + 8 + (sizeof(T) + 4) * size_;
    char *buffer = new char[buff_size];
    memcpy(buffer, &buff_size, sizeof(uint64_t));
    uint64_t off = sizeof(uint64_t);
    uint64_t sizeT = sizeof(T);
    if (size_ == 0)
    {
      uint64_t zero = 0;
      memcpy(buffer + off, &zero, sizeof(uint64_t));
      return buffer;
    }
    memcpy(buffer + off, &sizeT, sizeof(uint64_t));
    off += sizeof(uint64_t);

    Node< T > *node = head;
    while(node)
    {
      memcpy(buffer + off, &node->data, sizeof(T));
      off += sizeof(T);
      uint32_t num = 0;
      if (node->spec)
      {
        num = calcSpecNode(node->spec);
      }
      else
      {
        num = std::numeric_limits< uint32_t >::max();
      }
      memcpy(buffer + off, &num, sizeof(uint32_t));
      off += sizeof(uint32_t);
      node = node->next;
    }
    return buffer;
  }

  template< class T >
  LList< T > LList< T >::deserialize(const char *buffer)
  {
  }
}

#endif

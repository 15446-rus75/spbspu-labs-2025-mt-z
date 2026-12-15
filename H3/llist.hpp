#ifndef LLIST_HPP
#define LLIST_HPP

#include <cstddef>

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
    LList(const LList< T > &) = delete;
    LList(LList< T > &&) = delete;
    LList< T > &operator=(const LList< T > &) = delete;
    LList< T > &operator=(LList< T > &&) = delete;
    ~LList() noexcept;
    void append(const T &data);
    void erase() noexcept;
    void link(const T &data1, const T &data2) noexcept;
    size_t size() const noexcept;
  private:
    Node< T > *head;
    Node< T > *tail;
    size_t size_;

    void checkSpec() noexcept;
  };

  template< class T >
  LList< T >::LList() noexcept:
    head(nullptr),
    tail(nullptr),
    size_(0)
  {}

  template< class T >
  LList< T >::~LList() noexcept
  {
    while (head)
    {
      Node< T > *tmp = head->next;
      delete head;
      head = tmp;
    }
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
}

#endif

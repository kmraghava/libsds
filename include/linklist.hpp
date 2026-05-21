
#ifndef __sds_linklist_hpp
#define __sds_linklist_hpp

#include <climits>


namespace sds
{
    template <typename T>
    class linklist
    {
        private:
            struct linklist_node
            {
                linklist_node () = delete;
                linklist_node (const linklist_node &other) = delete;

                linklist_node (unsigned long index, const T &member)
                    : m_index(index),
                      m_member(member),
                      m_next(NULL),
                      m_prev(NULL)
                {}

                linklist_node& operator= (const linklist_node &other) = delete;

                bool operator== (const linklist_node& other) const { return m_index == other.m_index; }
                bool operator!= (const linklist_node& other) const { return m_index != other.m_index; }
                bool operator<  (const linklist_node& other) const { return m_index <  other.m_index; }
                bool operator<= (const linklist_node& other) const { return m_index <= other.m_index; }
                bool operator>  (const linklist_node& other) const { return m_index >  other.m_index; }
                bool operator>= (const linklist_node& other) const { return m_index >= other.m_index; }

                unsigned long   m_index;
                T               m_member;

                linklist_node  *m_next;
                linklist_node  *m_prev;
            };

        public:
            class iterator
            {
                public:
                    iterator ()                      : m_lnode(NULL)          {}
                    iterator (const iterator &other) : m_lnode(other.m_lnode) {}
                    iterator (linklist_node *lnode)  : m_lnode(lnode)         {}

                    iterator& operator= (const iterator &other)
                    {
                        m_lnode = other.m_lnode;
                        return *this;
                    }

                    bool operator== (const iterator& other) const { return *m_lnode == *other.m_lnode; }
                    bool operator!= (const iterator& other) const { return *m_lnode != *other.m_lnode; }
                    bool operator<  (const iterator& other) const { return *m_lnode <  *other.m_lnode; }
                    bool operator<= (const iterator& other) const { return *m_lnode <= *other.m_lnode; }
                    bool operator>  (const iterator& other) const { return *m_lnode >  *other.m_lnode; }
                    bool operator>= (const iterator& other) const { return *m_lnode >= *other.m_lnode; }

                    iterator& operator++ () { if (m_lnode && m_lnode->m_next) { m_lnode = m_lnode->m_next; } return *this; }
                    iterator& operator-- () { if (m_lnode && m_lnode->m_prev) { m_lnode = m_lnode->m_prev; } return *this; }

                    iterator operator++ (int) { iterator tmp(*this); ++(*this); return tmp; }
                    iterator operator-- (int) { iterator tmp(*this); --(*this); return tmp; }

                    iterator operator+ (unsigned long amount) { iterator tmp(*this); while (amount--) { ++tmp; } return tmp; }
                    iterator operator- (unsigned long amount) { iterator tmp(*this); while (amount--) { --tmp; } return tmp; }

                    explicit operator bool () const { return m_lnode != NULL; }

                    const T& operator*  () const { return  m_lnode->m_member; }
                    const T* operator-> () const { return &m_lnode->m_member; }

                    T& operator*  () { return  m_lnode->m_member; }
                    T* operator-> () { return &m_lnode->m_member; }

                    friend class linklist;

                private:
                    linklist_node  *m_lnode;
            };

            class const_iterator
            {
                public:
                    const_iterator ()                            : m_lnode(NULL)          {}
                    const_iterator (const const_iterator &other) : m_lnode(other.m_lnode) {}
                    const_iterator (const linklist_node *lnode)  : m_lnode(lnode)         {}

                    const_iterator& operator= (const const_iterator &other)
                    {
                        m_lnode = other.m_lnode;
                        return *this;
                    }

                    bool operator== (const const_iterator& other) const { return *m_lnode == *other.m_lnode; }
                    bool operator!= (const const_iterator& other) const { return *m_lnode != *other.m_lnode; }
                    bool operator<  (const const_iterator& other) const { return *m_lnode <  *other.m_lnode; }
                    bool operator<= (const const_iterator& other) const { return *m_lnode <= *other.m_lnode; }
                    bool operator>  (const const_iterator& other) const { return *m_lnode >  *other.m_lnode; }
                    bool operator>= (const const_iterator& other) const { return *m_lnode >= *other.m_lnode; }

                    const_iterator& operator++ () { if (m_lnode && m_lnode->m_next) { m_lnode = m_lnode->m_next; } return *this; }
                    const_iterator& operator-- () { if (m_lnode && m_lnode->m_prev) { m_lnode = m_lnode->m_prev; } return *this; }

                    const_iterator operator++ (int) { const_iterator tmp(*this); ++(*this); return tmp; }
                    const_iterator operator-- (int) { const_iterator tmp(*this); --(*this); return tmp; }

                    const_iterator operator+ (unsigned long amount) { const_iterator tmp(*this); while (amount--) { ++tmp; } return tmp; }
                    const_iterator operator- (unsigned long amount) { const_iterator tmp(*this); while (amount--) { --tmp; } return tmp; }

                    explicit operator bool () const { return m_lnode != NULL; }

                    const T& operator*  () const { return  m_lnode->m_member; }
                    const T* operator-> () const { return &m_lnode->m_member; }

                    friend class linklist;

                private:
                    const linklist_node  *m_lnode;
            };

        public:
            linklist ()
                : m_head(0, T()),
                  m_tail(ULONG_MAX, T()),
                  m_size(0)
            {
                m_head.m_prev = NULL;
                m_head.m_next = &m_tail;
                m_tail.m_prev = &m_head;
                m_tail.m_next = NULL;
            }

            linklist (const linklist &other)
                : linklist(other.begin(), other.end())
            {}

            linklist (linklist &&other)
                : linklist()
            {
                move_from(other);
            }

            linklist (unsigned long n)
                : linklist()
            {
                while (n--)
                    push_back(T());
            }

            linklist (const T &member, unsigned long n = 1)
                : linklist()
            {
                while (n--)
                    push_back(member);
            }

            linklist (const_iterator beg_pos, const_iterator end_pos)
                : linklist()
            {
                for (const_iterator pos = beg_pos; pos < end_pos; ++pos)
                    push_back(*pos);
            }

            ~linklist ()
            {
                clear();
            }

            linklist& operator= (const linklist &other)
            {
                /* Clear this linklist first */
                clear();

                /* And then add elements from the other linklist */
                for (const_iterator pos = other.begin(); pos < other.end(); ++pos)
                    push_back(*pos);

                return *this;
            }

            linklist& operator= (linklist &&other)
            {
                move_from(other);
                return *this;
            }

            void move_from (linklist &other)
            {
                /* Clear this linklist first */
                clear();

                if (!other.empty())
                {
                    /* Move the elements from the other linklist */
                    m_head.m_next = other.m_head.m_next;
                    m_tail.m_prev = other.m_tail.m_prev;
                    m_head.m_next->m_prev = &m_head;
                    m_tail.m_prev->m_next = &m_tail;

                    m_size = other.m_size;

                    /* Reset other list */
                    other.m_head.m_next = &other.m_tail;
                    other.m_tail.m_prev = &other.m_head;

                    other.m_size = 0;
                }
            }

            unsigned long size () const { return m_size; }

            bool empty () const { return m_size == 0; }

            T& first () { return m_head.m_next->m_member; }
            const T& first () const { return m_head.m_next->m_member; }

            T& last () { return m_tail.m_prev->m_member; }
            const T& last () const { return m_tail.m_prev->m_member; }

            iterator begin () { return iterator(m_head.m_next); }
            iterator end () { return iterator(&m_tail); }

            const_iterator begin () const { return const_iterator(m_head.m_next); }
            const_iterator end () const { return const_iterator(&m_tail); }

            iterator push_back (const T &member) { return insert(end(), member); }
            iterator push_front (const T &member) { return insert(begin(), member); }

            iterator insert (iterator pos, const T &member, unsigned long n = 1)
            {
                if (   pos.m_lnode
                    && pos.m_lnode != &m_head
                   )
                {
                    while (n--)
                    {
                        unsigned long   node_index = (pos.m_lnode->m_index + pos.m_lnode->m_prev->m_index) / 2;
                        linklist_node  *np = new linklist_node(node_index, member);

                        if (np)
                        {
                            np->m_next = pos.m_lnode;
                            np->m_prev = pos.m_lnode->m_prev;

                            np->m_prev->m_next = np;
                            np->m_next->m_prev = np;

                            m_size++;

                            --pos;
                        }
                        else
                            break;
                    }

                    if (n == 0)
                        return iterator(pos.m_lnode);
                }

                return end();
            }

            void remove (iterator pos)
            {
                if (   pos.m_lnode
                    && pos.m_lnode != &m_head
                    && pos.m_lnode != &m_tail
                   )
                {
                    linklist_node  *np = pos.m_lnode;

                    np->m_prev->m_next = np->m_next;
                    np->m_next->m_prev = np->m_prev;

                    delete np;
                    m_size--;
                }
            }

            void clear ()
            {
                while (!empty())
                    remove(begin());
            }

        private:
            linklist_node  m_head,
                           m_tail;

            unsigned long  m_size;
    };
}

#endif /* __sds_linklist_hpp */


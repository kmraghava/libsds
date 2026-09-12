
#ifndef __sds_dynamic_array_hpp
#define __sds_dynamic_array_hpp

#include <stdexcept>


namespace sds
{
    template <typename T>
    class dynamic_array
    {
        public:
            dynamic_array ()
                : m_members(NULL),
                  m_capacity(0),
                  m_size(0)
            {
                reserve(initial_capacity);
            }

            dynamic_array (long capacity)
                : m_members(NULL),
                  m_capacity(0),
                  m_size(0)
            {
                reserve(capacity);
            }

            dynamic_array (const T &member, long count = 1)
                : m_members(NULL),
                  m_capacity(0),
                  m_size(0)
            {
                if (count <= 0)
                    throw std::invalid_argument("count should be > 0");

                reserve(((count + capacity_increments) / capacity_increments) * capacity_increments);
                
                for (long ii = 0; ii < count; ii++)
                    m_members[ii] = member;

                m_size = count;
            }

            dynamic_array (const dynamic_array &other)
                : m_members(NULL),
                  m_capacity(0),
                  m_size(0)
            {
                *this = other;
            }

            dynamic_array (dynamic_array &&other)
            {
                move_from(other);
            }

            ~dynamic_array ()
            {
                if (m_members)
                    delete[] m_members;
            }

            dynamic_array& operator= (const dynamic_array &other)
            {
                reserve(other.m_capacity, true);

                for (long ii = 0; ii < other.m_size; ii++)
                    m_members[ii] = other.m_members[ii];

                m_size = other.m_size;

                return *this;
            }

            dynamic_array& operator= (dynamic_array &&other)
            {
                move_from(other);
                return *this;
            }

            void move_from (dynamic_array &other)
            {
                if (m_members)
                    delete[] m_members;

                m_members = other.m_members;
                m_size = other.m_size;
                m_capacity = other.m_capacity;

                other.m_members = NULL;
                other.m_size = 0;
                other.m_capacity = 0;
            }

            T& operator[] (long index)
            {
                if (index < 0 || index >= m_size)
                    throw std::out_of_range("index must be < dynamic_array size");

                return m_members[index];
            }

            const T& operator[] (long index) const
            {
                if (index < 0 || index >= m_size)
                    throw std::out_of_range("index must be < array size");

                return m_members[index];
            }

            void push_back (const T &member, long count = 1)
            {
                if (count <= 0)
                    throw std::invalid_argument("count should be > 0");

                reserve(((m_size + count + capacity_increments) / capacity_increments) * capacity_increments);

                for (long ii = 0; ii < count; ii++)
                {
                    m_members[m_size] = member;
                    m_size++;
                }
            }

            void insert (long pos, const T &member, long count = 1)
            {
                if (count <= 0)
                    throw std::invalid_argument("count should be > 0");

                if (pos < 0 || pos >= m_size)
                    throw std::out_of_range("pos should be >= 0 and < array size");

                reserve(((m_size + count + capacity_increments) / capacity_increments) * capacity_increments);
 
                for (long ii = m_size-1; ii >= pos; ii--)
                    m_members[ii + count] = m_members[ii];

                for (long ii = 0; ii < count; ii++)
                    m_members[pos + ii] = member;

                m_size += count;
            }

            void remove (long pos, long count = 1)
            {
                if (count <= 0)
                    throw std::invalid_argument("count should be > 0");

                if (pos < 0)
                    throw std::out_of_range("pos should be >= 0");

                if (pos >= m_size)
                    throw std::out_of_range("pos should be < array size");

                if (pos + count > m_size)
                    count = m_size - pos;

                for (long ii = pos; ii < m_size; ii++)
                {
                    if (ii + count < m_size)
                        m_members[ii] = m_members[ii + count];
                    else
                        m_members[ii] = T();
                }

                m_size -= count;
            }

            long size () { return m_size; }
            long capacity () { return m_capacity; }

            bool reserve (long capacity, bool discard_members = false)
            {
                if (capacity <= 0)
                    throw std::invalid_argument("capacity should be > 0");

                if (capacity > m_capacity)
                {
                    T  *new_block = new T[capacity];

                    m_capacity = capacity;

                    if (!discard_members)
                    {
                        for (long ii = 0; ii < m_size; ii++)
                            new_block[ii] = m_members[ii];
                    }

                    if (m_members)
                        delete[] m_members;

                    m_members = new_block;
                }
            }

        private:
            static long  initial_capacity = 10;
            static long  capacity_increments = 10;

        private:
            T     *m_members;
            long   m_size;
            long   m_capacity;
    };
}

#endif /* __sds_dynamic_array_hpp */
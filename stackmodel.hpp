#ifndef STACKMODEL_HPP
#define STACKMODEL_HPP

#include "model.hpp"

namespace stf { namespace sdb {

class StackModel : protected Model
{
public:
    StackModel(const char *filename)
        : Model(filename)
    {}

    template <class ModelT> ModelT *back()
    {
        return static_cast<ModelT*>(load(m_header.backPos()));
    }

    template <class ModelT> ModelT *push()
    {
        return static_cast<ModelT*>(save());
    }

    template <class ModelT> ModelT *pop()
    {
        if(m_header.size == 0) {
            throw std::string("bad index");
        }

        fseek(m_db_file, offset(m_header.backPos()), SEEK_SET);
        fread(m_alloc.mem(), m_alloc.offset(), 1, m_db_file);

        --m_header.size;
        m_header.writeTitle(m_db_file);
        return static_cast<ModelT *>(this);
    }
};

}}

#endif // STACKMODEL_HPP

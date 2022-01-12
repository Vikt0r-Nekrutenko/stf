#ifndef MODEL_HPP
#define MODEL_HPP

#include "fieldsallocator.hpp"

namespace stf {

class Model
{
public:
    Model();

protected:
    FieldsAllocator m_alloc;
};

}

#endif // MODEL_HPP

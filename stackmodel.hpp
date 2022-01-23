#ifndef STACKMODEL_HPP
#define STACKMODEL_HPP

#include "model.hpp"

namespace stf { namespace sdb {

class StackModel : protected Model
{
public:
    StackModel(const char *filename);

    template <class ModelT> ModelT *back();
    template <class ModelT> ModelT *pop();
    template <class ModelT> ModelT *push();
};

}}

#endif // STACKMODEL_HPP

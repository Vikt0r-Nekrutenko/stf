#ifndef STACKMODEL_HPP
#define STACKMODEL_HPP

#include "model.hpp"

namespace stf { namespace sdb {

class StackModel : protected Model
{
public:
    StackModel(const char *filename);
};
}}

#endif // STACKMODEL_HPP

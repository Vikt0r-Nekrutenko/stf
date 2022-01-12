#include "fields.hpp"
#include <cstring>

char *stf::CharField::operator =(const char *val)
{
    if(std::strlen(val) >= MAX_CHAR_FIELD_SIZE) {
        throw "char field is too long";
    }
    strcpy(m_ptr, val);
    return m_ptr;
}

char *stf::CharField::operator ()() const
{
    return m_ptr;
}

#ifndef MODEL_HPP
#define MODEL_HPP

#include "fieldsallocator.hpp"
#include <cstdio>
#include <vector>

namespace stf {

enum class FieldID : uint8_t
{
    INTF    = 'I',
    FLOATF  = 'F',
    DATEF   = 'D',
    SCHARF  = 'S',
    MCHARF  = 'M',
    LCHARF  = 'L'
};

class STF_EXPORT Model
{
public:
    Model(const char *dbFileName);
    void save();
    void load(uint32_t id);

    inline const FieldsAllocator& alloc() const
    {
        return m_alloc;
    }

    FieldsAllocator& alloc(const FieldID& fid);

protected:

    FieldsAllocator m_alloc;
    std::vector<FieldID> m_title;
    FILE *m_db_file = nullptr;
    bool m_isCreated = false;

    void writeTitle();
    void readTitle();
};

}
#endif // MODEL_HPP

#ifndef MODEL_HPP
#define MODEL_HPP

#include "fieldsallocator.hpp"
#include <cstdio>
#include <vector>

namespace stf {

constexpr unsigned TITLE_LENGTH = MAX_FIELDS_SIZE / sizeof(int);

enum class FieldID : uint8_t
{
    INTF    = 'I',
    FLOATF  = 'F',
    DATEF   = 'D',
    SCHARF  = 'S',
    MCHARF  = 'M',
    LCHARF  = 'L'
};

class _Model
{
public:
    _Model(const char *dbFileName);

    virtual _Model *front() { return load(0); };
    virtual _Model *back() {return load(m_db_fileSize - m_alloc.offset()); }

    virtual _Model *save();
    virtual _Model *load(uint32_t id);

    inline const FieldsAllocator& alloc() const
    {
        return m_alloc;
    }

    FieldsAllocator& alloc(const FieldID& fid);

protected:

    FieldsAllocator m_alloc;
    FieldID m_title[TITLE_LENGTH];
    FILE *m_db_file = nullptr;
    long m_db_fileSize = 0;
    unsigned m_tptr = 0;
    bool m_isCreated = false;
    bool m_isVerified = false;

    void writeTitle();
    void readTitle();
    void addFieldToTitle(const FieldID& fid);
};

}
#endif // MODEL_HPP

#ifndef DBHEADER_HPP
#define DBHEADER_HPP

#include "fieldsallocator.hpp"
#include <cstring>
#include <cstdio>
#include <string>
#include <vector>

namespace stf { namespace sdb {

constexpr unsigned TITLE_LENGTH = MAX_FIELDS_SIZE / sizeof(int);

enum class FieldID : uint16_t
{
    INTF    = 'I',
    FLOATF  = 'F',
    TIMEF   = 'D',
    SCHARF  = 'S',
    MCHARF  = 'M',
    LCHARF  = 'L'
};

struct FieldRecord
{
    FieldID fid;
    uint16_t fcount;
};

class STF_EXPORT Header
{
public:
    uint32_t size = 0;

    uint32_t backPos() const;

    void writeTitle(FILE *dbFile);

    void addFieldToTitle(const FieldRecord &fid);

    void readSize(FILE *dbFile);

    bool titleIsSame(FILE *dbFile);

    uint32_t sizeofHeader() const;

private:
    std::vector<FieldRecord> m_title;
    uint32_t m_tptr = 0;
};

}}

#endif // DBHEADER_HPP

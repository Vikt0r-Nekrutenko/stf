#ifndef DBHEADER_HPP
#define DBHEADER_HPP

#include "fieldsallocator.hpp"
#include <cstring>
#include <cstdio>
#include <string>
#include <vector>

namespace stf { namespace sdb {

constexpr unsigned TITLE_LENGTH = MAX_FIELDS_SIZE / sizeof(int);

enum class FieldID : uint8_t
{
    INTF    = 'I',
    FLOATF  = 'F',
    TIMEF   = 'D',
    SCHARF  = 'S',
    MCHARF  = 'M',
    LCHARF  = 'L'
};

class STF_EXPORT Header
{
public:
    uint32_t size = 0;

    Header();

    uint32_t backPos() const;

    void writeTitle(FILE *dbFile);

    void addFieldToTitle(const FieldID &fid);

    void readSize(FILE *dbFile);

    bool titleIsSame(FILE *dbFile);

private:
    FieldID m_title[TITLE_LENGTH];
    uint32_t m_tptr = 0;
};

class STF_EXPORT DynamicHeader
{
public:
    struct FieldTitleRecord
    {
        FieldID fid;
        uint32_t fcount;
    };

    void writeTitle(FILE *dbFile);
    void addFieldToTitle(const FieldTitleRecord &fid);
private:
    std::vector<FieldTitleRecord> m_title;
};

}}

#endif // DBHEADER_HPP

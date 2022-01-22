#ifndef DBHEADER_HPP
#define DBHEADER_HPP

#include "fieldsallocator.hpp"
#include <cstring>
#include <cstdio>
#include <string>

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

class Header
{
public:

    FieldID m_title[TITLE_LENGTH];
    uint32_t m_tptr = 0;
    uint32_t m_size = 0;

    Header()
    {
        memset(m_title, 0, TITLE_LENGTH);
    }

    inline uint32_t backPos() const { return m_size > 0 ? m_size - 1 : 0; }
    inline uint32_t size() const { return m_size; }

    void writeTitle(FILE *dbFile)
    {
        fseek(dbFile, 0, SEEK_SET);
        fwrite(&m_size, sizeof(m_size), 1, dbFile);
        fwrite(m_title, sizeof(FieldID), TITLE_LENGTH, dbFile);
    }

    void addFieldToTitle(const stf::FieldID &fid)
    {
        if(m_tptr < TITLE_LENGTH - 1) {
            m_title[m_tptr++] = fid;
        } else throw std::string("memory isn't enouth [title adding operation]");
    }

    void readSize(FILE *dbFile)
    {
        fseek(dbFile, 0, SEEK_SET);
        fread(&m_size, sizeof (m_size), 1, dbFile);
    }

    bool titleIsSame(FILE *dbFile)
    {
        readSize(dbFile);
        for(FieldID fid : m_title) {
            FieldID id;
            fread(&id, sizeof(FieldID), 1, dbFile);

            if(id != fid) {
                return false;
            }
        }
        return true;
    }
};


}

#endif // DBHEADER_HPP

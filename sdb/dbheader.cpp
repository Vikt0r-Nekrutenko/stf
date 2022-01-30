#include "dbheader.hpp"

uint32_t stf::sdb::Header::backPos() const { return size > 0 ? size - 1 : 0; }

void stf::sdb::Header::writeTitle(FILE *dbFile)
{
    fseek(dbFile, 0, SEEK_SET);
    fwrite(&size, sizeof(size), 1, dbFile);
    fwrite(m_title.data(), sizeof(FieldRecord), m_title.size(), dbFile);
}

void stf::sdb::Header::addFieldToTitle(const FieldRecord &fid)
{
    m_title.push_back(fid);
}

void stf::sdb::Header::readSize(FILE *dbFile)
{
    fseek(dbFile, 0, SEEK_SET);
    fread(&size, sizeof (size), 1, dbFile);
}

bool stf::sdb::Header::titleIsSame(FILE *dbFile)
{
    readSize(dbFile);
    for(const FieldRecord& frec : m_title) {
        FieldRecord rec;
        fread(&rec.fid, sizeof(FieldID), 1, dbFile);
        fread(&rec.fcount, sizeof(uint16_t), 1, dbFile);

        if(rec.fid != frec.fid ||
           rec.fcount != frec.fcount)
        {
            return false;
        }
    }
    return true;
}

uint32_t stf::sdb::Header::sizeofHeader() const
{
    return sizeof(size) + m_title.size() * sizeof(FieldRecord);
}

#include "dbheader.hpp"


stf::Header::Header()
{
    memset(m_title, 0, TITLE_LENGTH);
}

uint32_t stf::Header::backPos() const { return size > 0 ? size - 1 : 0; }

void stf::Header::writeTitle(FILE *dbFile)
{
    fseek(dbFile, 0, SEEK_SET);
    fwrite(&size, sizeof(size), 1, dbFile);
    fwrite(m_title, sizeof(FieldID), TITLE_LENGTH, dbFile);
}

void stf::Header::addFieldToTitle(const FieldID &fid)
{
    if(m_tptr < TITLE_LENGTH - 1) {
        m_title[m_tptr++] = fid;
    } else throw std::string("memory isn't enouth [title adding operation]");
}

void stf::Header::readSize(FILE *dbFile)
{
    fseek(dbFile, 0, SEEK_SET);
    fread(&size, sizeof (size), 1, dbFile);
}

bool stf::Header::titleIsSame(FILE *dbFile)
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

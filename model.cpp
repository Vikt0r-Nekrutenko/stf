#include "model.hpp"
#include <cstring>

stf::Model::Model(const char *dbFileName)
{
    memset(m_title, 0, TITLE_LENGTH);
    m_db_file = fopen(dbFileName, "rb+");

    if(m_db_file == nullptr) {
        m_db_file = fopen(dbFileName, "wb+");
        m_isCreated = true;
    }
}

void stf::Model::save()
{
    if(m_isCreated) {
        writeTitle();
        m_isCreated = false;
    }

    fwrite(m_alloc.mem(), m_alloc.offset(), 1, m_db_file);
}

void stf::Model::load(uint32_t id)
{
    if(m_isVerified) {
        fseek(m_db_file, m_alloc.offset() * id, SEEK_SET);
        fread(m_alloc.mem(), m_alloc.offset(), 1, m_db_file);
    } else {
        readTitle();
    }
}

stf::FieldsAllocator &stf::Model::alloc(const stf::FieldID &fid)
{
    addFieldToTitle(fid);
    return m_alloc;
}

void stf::Model::writeTitle()
{
    for(FieldID fid : m_title) {
        fwrite(&fid, sizeof(FieldID), 1, m_db_file);
    }
}

void stf::Model::readTitle()
{
    for(FieldID fid : m_title) {
        FieldID id;
        fread(&id, sizeof(FieldID), 1, m_db_file);

        if(id != fid) {
            throw "title isn't same";
        }
    }
}

void stf::Model::addFieldToTitle(const stf::FieldID &fid)
{
    if(m_tptr < TITLE_LENGTH - 1) {
        m_title[m_tptr++] = fid;
    } else throw "memory isn't enouth [title adding operation]";
}

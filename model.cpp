#include "model.hpp"
#include <cstring>

stf::_Model::_Model(const char *dbFileName)
{
    memset(m_title, 0, TITLE_LENGTH);
    m_db_file = fopen(dbFileName, "ab+");

    fseek(m_db_file, 0, SEEK_END);
    if((m_db_fileSize = ftell(m_db_file)) == 0) {
        m_isCreated = true;
    }
    fseek(m_db_file, 0, SEEK_SET);
}

stf::_Model *stf::_Model::save()
{
    if(m_isCreated) {
        writeTitle();
        m_isCreated = false;
    }

    fwrite(m_alloc.mem(), m_alloc.offset(), 1, m_db_file);
    return this;
}

stf::_Model *stf::_Model::load(uint32_t id)
{
    if(!m_isVerified) {
        readTitle();
    }

    long seek = m_alloc.offset() * id + TITLE_LENGTH;
    if(seek >= m_db_fileSize) throw "bad index";

    fseek(m_db_file, seek, SEEK_SET);
    fread(m_alloc.mem(), m_alloc.offset(), 1, m_db_file);

    return this;
}

stf::FieldsAllocator &stf::_Model::alloc(const stf::FieldID &fid)
{
    addFieldToTitle(fid);
    return m_alloc;
}

void stf::_Model::writeTitle()
{
    for(FieldID fid : m_title) {
        fwrite(&fid, sizeof(FieldID), 1, m_db_file);
    }
}

void stf::_Model::readTitle()
{
    fseek(m_db_file, 0, SEEK_SET);
    for(FieldID fid : m_title) {
        FieldID id;
        fread(&id, sizeof(FieldID), 1, m_db_file);

        if(id != fid) {
            throw "title isn't same";
        }
    }
    m_isVerified = true;
}

void stf::_Model::addFieldToTitle(const stf::FieldID &fid)
{
    if(m_tptr < TITLE_LENGTH - 1) {
        m_title[m_tptr++] = fid;
    } else throw "memory isn't enouth [title adding operation]";
}

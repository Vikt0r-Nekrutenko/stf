#include "model.hpp"

stf::Model::Model(const char *dbFileName)
{
    m_db_file = fopen(dbFileName, "rb+");

    if(m_db_file == nullptr) {
        printf("CREATED\n");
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
    fseek(m_db_file, m_alloc.offset() * id, SEEK_SET);
    fread(m_alloc.mem(), m_alloc.offset(), 1, m_db_file);
}

stf::FieldsAllocator &stf::Model::alloc(const stf::FieldID &fid)
{
    m_title.push_back(fid);
    return m_alloc;
}

void stf::Model::writeTitle()
{
    size_t tsz = m_title.size();
    fwrite(&tsz, sizeof(std::size_t), 1, m_db_file);

    for(FieldID fid : m_title) {
        fwrite(&fid, sizeof(FieldID), 1, m_db_file);
    }
}

void stf::Model::readTitle()
{

}

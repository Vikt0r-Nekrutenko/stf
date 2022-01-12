#include "model.hpp"

stf::Model::Model(const char *dbFileName)
{
    m_db_file = fopen(dbFileName, "ab+");

    if(m_db_file == nullptr) {
        m_db_file = fopen(dbFileName, "wb+");
    }
}

void stf::Model::save()
{
    fwrite(m_alloc.mem(), m_alloc.offset(), 1, m_db_file);
}

void stf::Model::load(uint32_t id)
{
    fseek(m_db_file, m_alloc.offset() * id, SEEK_SET);
    fread(m_alloc.mem(), m_alloc.offset(), 1, m_db_file);
}

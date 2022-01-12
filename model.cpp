#include "model.hpp"

stf::Model::Model(const char *dbFileName)
{
    m_db_file = fopen(dbFileName, "ab+");

    if(m_db_file == nullptr) {
        m_db_file = fopen(dbFileName, "wb+");
    }
}

void stf::Model::save() const
{
    fwrite(m_alloc.mem(), m_alloc.offset(), 1, m_db_file);
}

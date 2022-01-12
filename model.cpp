#include "model.hpp"

stf::Model::Model(const char *dbFileName)
{
    m_db_file = fopen(dbFileName, "ab+");

    if(m_db_file == nullptr) {
        m_db_file = fopen(dbFileName, "wb+");
    }
}

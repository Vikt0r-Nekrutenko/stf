#include "model.hpp"

stf::Model::Model(const char *dbFileName)
    : m_qres(this)
{
    m_db_file = fopen(dbFileName, "r+b");

    if(m_db_file == NULL) {
        m_db_file = fopen(dbFileName, "w+b");
        m_isCreated = true;
    } else {
        m_header.readSize(m_db_file);
    }
}

stf::FieldsAllocator &stf::Model::alloc(const stf::FieldID &fid)
{
    m_header.addFieldToTitle(fid);
    return m_alloc;
}

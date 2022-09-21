#include "model.hpp"

stf::sdb::Model::Model(const char *dbFileName)
    : query(this)
{
    m_db_file = fopen(dbFileName, "r+b");

    if(m_db_file == NULL) {
        m_db_file = fopen(dbFileName, "w+b");
    } else {
        m_header.readSize(m_db_file);
    }
}

stf::sdb::FieldsAllocator &stf::sdb::Model::alloc(const stf::sdb::FieldRecord &fid)
{
    m_header.addFieldToTitle(fid);
    return m_alloc;
}

stf::sdb::Model::QueryResult *stf::sdb::Model::all()
{
    query.clear();
    for(int64_t i = m_header.backPos(); i >= 0; --i) {
        query.push_back(i);
    }
    return &query;
}

void stf::sdb::Model::remove(uint32_t indx)
{
    if(indx >= m_header.size) {
        throw std::string("bad index");
    }

    fseek(m_db_file, offset(m_header.backPos()), SEEK_SET);
    fread(m_alloc.mem(), m_alloc.offset(), 1, m_db_file);

    fseek(m_db_file, offset(indx), SEEK_SET);
    fwrite(m_alloc.mem(), m_alloc.offset(), 1, m_db_file);

    --m_header.size;
    m_header.writeTitle(m_db_file);
}

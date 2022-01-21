#ifndef MODEL_HPP
#define MODEL_HPP

#include "fieldsallocator.hpp"
#include <string>
#include <cstdio>
#include <cstring>
#include <vector>
#include <functional>

namespace stf {

constexpr unsigned TITLE_LENGTH = MAX_FIELDS_SIZE / sizeof(int);

enum class FieldID : uint8_t
{
    INTF    = 'I',
    FLOATF  = 'F',
    DATEF   = 'D',
    SCHARF  = 'S',
    MCHARF  = 'M',
    LCHARF  = 'L'
};

class Header
{
public:

    FieldID m_title[TITLE_LENGTH];
    uint32_t m_tptr = 0;
    uint32_t m_size = 0;

    Header()
    {
        memset(m_title, 0, TITLE_LENGTH);
    }

    inline uint32_t backPos() const { return m_size > 0 ? m_size - 1 : 0; }
    inline uint32_t size() const { return m_size; }

    void writeTitle(FILE *dbFile)
    {
        fseek(dbFile, 0, SEEK_SET);
        fwrite(&m_size, sizeof(m_size), 1, dbFile);
        fwrite(m_title, sizeof(FieldID), TITLE_LENGTH, dbFile);
    }

    void addFieldToTitle(const stf::FieldID &fid)
    {
        if(m_tptr < TITLE_LENGTH - 1) {
            m_title[m_tptr++] = fid;
        } else throw std::string("memory isn't enouth [title adding operation]");
    }

    void readSize(FILE *dbFile)
    {
        fseek(dbFile, 0, SEEK_SET);
        fread(&m_size, sizeof (m_size), 1, dbFile);
    }

    bool titleIsSame(FILE *dbFile)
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
};

class STF_EXPORT Model
{
public:
    class QueryResult : public std::vector<int64_t>
    {
    public:
        QueryResult(Model *model) : std::vector<int64_t>(), m_model(model) { }

        template<class ModelT = Model>
        ModelT* get(size_type indx)
        {
            return static_cast<ModelT *>(m_model->load(indx));
        }

        template<class ModelT = Model>
        const ModelT* get(size_type indx) const
        {
            return static_cast<const ModelT *>(m_model->load(indx));
        }

    private:
        Model *m_model = nullptr;
    };

public:

    Model(const char *dbFileName);
    virtual ~Model() { fclose(m_db_file); }

    inline uint64_t offset(uint32_t indx) const { return m_alloc.offset() * indx + sizeof (m_header); }
    inline const FieldsAllocator& alloc() const { return m_alloc; }

    template <class ModelT = Model>
    ModelT *save()
    {
        m_header.m_size++;
        m_header.writeTitle(m_db_file);

        fseek(m_db_file, offset(m_header.backPos()), SEEK_SET);
        fwrite(m_alloc.mem(), m_alloc.offset(), 1, m_db_file);
        return static_cast<ModelT *>(this);
    }

    template <class ModelT = Model>
    ModelT *update(uint32_t indx)
    {
        if(indx >= m_header.size()) {
            throw std::string("bad idex when force storing");
        }

        fseek(m_db_file, offset(indx), SEEK_SET);
        fwrite(m_alloc.mem(), m_alloc.offset(), 1, m_db_file);
        return static_cast<ModelT *>(this);
    }

    template<class FieldT, class ValueT>
    QueryResult *filter(const FieldT &field,
                        const ValueT &value,
                        const std::function<bool(const FieldT &,
                                                 const ValueT &)> &compf)
    {
        m_qres.clear();
        for(int64_t i = (int64_t)m_header.backPos(); i >= 0;  --i) {
            load(i);

            if(compf(field, value)) {
                m_qres.push_back(i);
            }
        }
        return &m_qres;
    }

    template<class FieldT, class ValueT>
    QueryResult *sort(const FieldT &field, const int type = 0)
    {
        m_qres.clear();
        for(int64_t i = m_header.backPos(); i >= 0; --i) {
            m_qres.push_back(i);
        }

        std::sort(m_qres.begin(), m_qres.end(), [this, &field, &type](const int64_t i, const int64_t j){
            load(i);
            ValueT it = field();

            load(j);
            ValueT jt = field();

            return type ? it < jt : jt > it;
        });

        return &m_qres;
    }


    template <class ModelT = Model>
    ModelT *load(uint32_t indx)
    {
        if(!m_isVerified) {
            m_isVerified = m_header.titleIsSame(m_db_file);

            if(!m_isVerified) {
                throw std::string("title isn't same");
            }
        }

        if(indx >= m_header.size()) {
            throw std::string("bad index");
        }

        fseek(m_db_file, offset(indx), SEEK_SET);
        fread(m_alloc.mem(), m_alloc.offset(), 1, m_db_file);

        return static_cast<ModelT *>(this);
    }

    void remove(uint32_t indx)
    {
        if(indx >= m_header.size()) {
            throw std::string("bad index");
        }

        fseek(m_db_file, offset(m_header.backPos()), SEEK_SET);
        fread(m_alloc.mem(), m_alloc.offset(), 1, m_db_file);

        fseek(m_db_file, offset(indx), SEEK_SET);
        fwrite(m_alloc.mem(), m_alloc.offset(), 1, m_db_file);

        --m_header.m_size;
        m_header.writeTitle(m_db_file);
    }

    FieldsAllocator& alloc(const FieldID& fid);

//protected:

    FieldsAllocator m_alloc;
    Header m_header;
    QueryResult m_qres;
    FILE *m_db_file = NULL;
    bool m_isCreated = false;
    bool m_isVerified = false;
};

}
#endif // MODEL_HPP

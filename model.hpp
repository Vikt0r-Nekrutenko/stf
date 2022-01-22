#ifndef MODEL_HPP
#define MODEL_HPP

#include "fieldsallocator.hpp"
#include "dbheader.hpp"
#include <vector>
#include <functional>

namespace stf {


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
        m_header.size++;
        m_header.writeTitle(m_db_file);

        fseek(m_db_file, offset(m_header.backPos()), SEEK_SET);
        fwrite(m_alloc.mem(), m_alloc.offset(), 1, m_db_file);
        return static_cast<ModelT *>(this);
    }

    template <class ModelT = Model>
    ModelT *update(uint32_t indx)
    {
        if(indx >= m_header.size) {
            throw std::string("bad idex when force storing");
        }

        fseek(m_db_file, offset(indx), SEEK_SET);
        fwrite(m_alloc.mem(), m_alloc.offset(), 1, m_db_file);
        return static_cast<ModelT *>(this);
    }

    QueryResult *all()
    {
        for(int64_t i = m_header.backPos(); i >= 0; --i) {
            query.push_back(i);
        }
        return &query;
    }

    template<class FieldT, class ValueT>
    QueryResult *filter(const FieldT &field,
                        const ValueT &value,
                        const std::function<bool(const FieldT &,
                                                 const ValueT &)> &compf)
    {
        query.clear();
        for(int64_t i = (int64_t)m_header.backPos(); i >= 0;  --i) {
            load(i);

            if(compf(field, value)) {
                query.push_back(i);
            }
        }
        return &query;
    }

    template<class FieldT, class ValueT>
    QueryResult *filter(const FieldT &field,
                        const ValueT &valueL,
                        const ValueT &valueR,
                        const std::function<bool(const FieldT &,
                                                 const ValueT &,
                                                 const ValueT &)> &compf)
    {
        query.clear();
        for(int64_t i = (int64_t)m_header.backPos(); i >= 0;  --i) {
            load(i);

            if(compf(field, valueL, valueR)) {
                query.push_back(i);
            }
        }
        return &query;
    }

    template<class FieldT, class ValueT>
    QueryResult *sort(const FieldT &field, const int type = 0)
    {
        query.clear();
        for(int64_t i = m_header.backPos(); i >= 0; --i) {
            query.push_back(i);
        }

        std::sort(query.begin(), query.end(), [this, &field, &type](const int64_t i, const int64_t j){
            load(i);
            ValueT it = field();

            load(j);
            ValueT jt = field();

            return type ? it < jt : jt > it;
        });

        return &query;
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

        if(indx >= m_header.size) {
            throw std::string("bad index");
        }

        fseek(m_db_file, offset(indx), SEEK_SET);
        fread(m_alloc.mem(), m_alloc.offset(), 1, m_db_file);

        return static_cast<ModelT *>(this);
    }

    void remove(uint32_t indx)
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

    FieldsAllocator& alloc(const FieldID& fid);

    QueryResult query;

protected:

    FieldsAllocator m_alloc;
    Header m_header;
    FILE *m_db_file = NULL;
    bool m_isVerified = false;
};

}
#endif // MODEL_HPP

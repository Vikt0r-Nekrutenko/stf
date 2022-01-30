#ifndef MODEL_HPP
#define MODEL_HPP

#include "fieldsallocator.hpp"
#include "dbheader.hpp"
#include <vector>
#include <functional>

namespace stf { namespace sdb {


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

        /** Filter by selected field.
         *  Example:
         *  QueryResult *qres = model.query.filter<IntField, int>(model.id, 7, IntField::isEq);*/
        template<class FieldT, class ValueT>
        QueryResult *filter(const FieldT &field,
                            const ValueT &value,
                            const std::function<bool(const FieldT &,
                                                     const ValueT &)> &compf)
        {
            clear();
            for(int64_t i = (int64_t)m_model->header().backPos(); i >= 0;  --i) {
                m_model->load(i);

                if(compf(field, value)) {
                    push_back(i);
                }
            }
            return this;
        }

        /** Filter by selected field. Allow reuse result previous query.function.
         *  Example:
         *  QueryResult *qres = model.query.filter<IntField, int>(model.id, 7, IntField::isEq).
         *                                  filterNext<CharSmallField, char*>(model.name, "viktor", CharSmallField::isEq);*/
        template<class FieldT, class ValueT>
        QueryResult *filterNext(const FieldT &field,
                                const ValueT &value,
                                const std::function<bool(const FieldT &,
                                                         const ValueT &)> &compf)
        {
            for(auto it = begin(); it != end(); ) {
                m_model->load(*it);

                if(!compf(field, value)) {
                    it = erase(it);
                } else {
                    it++;
                }
            }
            return this;
        }

        /** Filter by selected field. Value must be beetween valueL and valueR.
         *  Example:
         *  QueryResult *qres = model.query.filter<IntField, int>(model.id, 7, 10, IntField::isBt);*/
        template<class FieldT, class ValueT>
        QueryResult *filter(const FieldT &field,
                            const ValueT &valueL,
                            const ValueT &valueR,
                            const std::function<bool(const FieldT &,
                                                     const ValueT &,
                                                     const ValueT &)> &compf)
        {
            clear();
            for(int64_t i = (int64_t)m_model->header().backPos(); i >= 0;  --i) {
                m_model->load(i);

                if(compf(field, valueL, valueR)) {
                    push_back(i);
                }
            }
            return this;
        }

        /** Sort by selected field. Use type = 0 for sorting from min to max,
         *  and non zero value for max to min.
         *  Example:
         *  QueryResult *qres = model.query.sort<IntField, int>(model.id, 0);*/
        template<class FieldT, class ValueT>
        QueryResult *sort(const FieldT &field, const int type = 0)
        {
            clear();
            for(int64_t i = m_model->header().backPos(); i >= 0; --i) {
                push_back(i);
            }

            return sortNext<FieldT, ValueT>(field, type);;
        }

        /** Sort by selected field. Allow reuse result previous query.function.
         *  Use type = 0 for sorting from min to max,
         *  and non zero value for max to min.
         *  Example:
         *  QueryResult *qres = model.query.filter<IntField, int>(model.id, 7, 10, IntField::isBt)->
         *                                  query.sort<IntField, int>(model.id, 0);*/
        template<class FieldT, class ValueT>
        QueryResult *sortNext(const FieldT &field, const int type = 0)
        {
            std::sort(begin(), end(), [this, &field, &type](const int64_t i, const int64_t j){
                m_model->load(i);
                ValueT it = field();

                m_model->load(j);
                ValueT jt = field();

                return type ? it < jt : jt > it;
            });

            return this;
        }

    private:
        Model *m_model = nullptr;
    };

public:
    QueryResult query;

    Model(const char *dbFileName);
    virtual ~Model() { fclose(m_db_file); }

    inline uint64_t offset(uint32_t indx) const { return m_alloc.offset() * indx + m_header.sizeofHeader(); }
    inline const FieldsAllocator& alloc() const { return m_alloc; }
    inline const Header& header() const { return m_header; }

    QueryResult *all();
    void remove(uint32_t indx);
    FieldsAllocator& alloc(const FieldRecord& fid);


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

protected:

    FieldsAllocator m_alloc;
    DynamicFieldsAllocator m_dalloc;
    Header m_header;
    FILE *m_db_file = NULL;
    bool m_isVerified = false;
};

class IntVecField
{
public:
    IntVecField(Model *model, const uint32_t size)
    {
        m_ptr = (int *)model->alloc(FieldID::INTF).allocate(sizeof(int) * size);
        this->size = size;
    }

    IntVecField(Model *model, const std::vector<int>& v)
    {
        m_ptr = (int *)model->alloc(FieldID::INTF).allocate(sizeof(int) * v.size());
        size = v.size();

        for (size_t i = 0; i < v.size(); ++i) {
            memcpy(&m_ptr[i], &v.data()[i], 4);
        }
    }

    std::vector<int> operator() ()
    {
        std::vector<int> v;
        for(uint32_t i = 0; i < size; ++i) {
            v.push_back(m_ptr[i]);
        }
        return v;
    }

    int *m_ptr;
    uint32_t size;
};

}}
#endif // MODEL_HPP

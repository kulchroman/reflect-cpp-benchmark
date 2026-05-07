#pragma once

#include <string>
#include <vector>

using Registers = std::vector<int>;

template <class TOption>
class PropertyEntity
{
public:
    explicit PropertyEntity(TOption defaultValue) : _v(defaultValue) {}

    PropertyEntity(const PropertyEntity &rhs) : _v(rhs._v), _registers(rhs._registers) {}

    PropertyEntity &operator=(const PropertyEntity &rhs)
    {
        if (this != &rhs)
        {
            _v = rhs._v;
            _registers = rhs._registers;
        }

        return *this;
    }

    TOption value() const { return _v; }
    void setValue(const TOption &v) { _v = v; }

    const Registers &registers() const { return _registers; }
    void setRegisters(const Registers &r) { _registers = r; }
    void clearRegisters() { _registers.clear(); }

    /*!
     * \brief setName stores the \param name, which stores the property name
     */
    void setName(std::string name) { _name = std::move(name); }

    /*!
     * \brief getName return the property name
     */
    const std::string &getName() const { return _name; }

private:
    TOption _v;
    Registers _registers;
    std::string _name;
};

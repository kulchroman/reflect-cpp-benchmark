#pragma once

#include "propertyentity.h"

namespace rfl
{
template <typename T>
struct Reflector;
} // namespace rfl

// add bench for this
template <class TOption>
class Property
{
public:
    using Type = TOption;

    enum class State
    {
        Correct,
        UserDefined,
        NoneValue
    };

    Property() = default;

    explicit Property(TOption defaultValue) : _property{ defaultValue } {}

    Property(const Property &rhs) : _state{ rhs._state }, _property{ rhs._property } {}

    ~Property() = default;

    Property &operator=(const Property &rhs)
    {
        if (this != &rhs)
        {
            _state = rhs._state;
            _property = rhs._property;
        }

        return *this;
    }

    TOption value() const { return _property.value(); }
    void setValue(TOption value)
    {
        if (_property.registers().empty())
            return;

        _property.setValue(value);
        setState(State::Correct);
    }

    const Registers &registers() const { return _property.registers(); }
    void setRegisters(const Registers &r) { _property.setRegisters(r); }
    void setRegister(int r) { _property.setRegisters({ r }); }
    void clearRegisters() { _property.clearRegisters(); }

    State state() const { return _state; }

    /*!
     * \brief isValid \return true in case state is correct and not user sedined or none.
     */
    bool isValid() const { return _state != State::NoneValue && _state != State::UserDefined; }

    /*!
     * \brief isEqual \return true property currently set as \param test. Otherwise return false.
     */
    bool isEqual(const TOption &test) const
    {
        if (!isValid())
            return false;
        return (_property.value() == test);
    }

    /*!
     * \brief setName stores the \param name, which stores the property name
     */
    void setName(std::string name) { _property.setName(std::move(name)); }

    /*!
     * \brief getName return the property name
     */
    std::string getName() const { return _property.getName(); }

    PropertyEntity<TOption> propertyEntity() const { return _property; }

private:
    void setState(State s)
    {
        _state = s;
    }

    template <typename T>
    friend struct rfl::Reflector;

    State _state{ State::NoneValue };
    PropertyEntity<TOption> _property{ TOption{} };
};

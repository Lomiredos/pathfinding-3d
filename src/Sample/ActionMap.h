#pragma once

#include "../LightEngine/InputManager.h"
#include "KeyBinding.h"

#include <type_traits>
#include <unordered_map>

namespace ee::input
{
    template <typename T>
    class ActionMap
    {
    private:
        std::unordered_map<T, std::vector<KeyBinding>> m_actions;

    public:
        size_t getSize() const { return m_actions.size(); }

        void bind(T _action, const std::vector<std::pair<Input, TriggerState>>& _cond)
        {
            m_actions[_action].push_back(KeyBinding{_cond});
        }

        bool isActive(T _action) const
        {
            auto it = m_actions.find(_action);
            if (it == m_actions.end())
                return false;

            for (const KeyBinding& combo : it->second)
            {
                if (combo.inputs.empty())
                    continue;

                bool valide = true;
                for (const auto& [input, state] : combo.inputs)
                {
                    if (isTriggered(input, state) == false)
                    {
                        valide = false;
                        break;
                    }
                }
                if (valide)
                    return true;
            }
            return false;
        }

    private:
        static bool isTriggered(const Input& _input, TriggerState _state)
        {
            const InputManager* inputManager = InputManager::Get();

            return std::visit([inputManager, _state](auto _val) -> bool
            {
                if constexpr (std::is_same_v<decltype(_val), MouseButton>)
                {
                    int button = static_cast<int>(_val);
                    switch (_state)
                    {
                    case TriggerState::Down:
                        return inputManager->IsMouseDown(button);
                    case TriggerState::Held:
                        return inputManager->IsMouseHeld(button);
                    case TriggerState::Released:
                        return inputManager->IsMouseUp(button);
                    }
                }
                else
                {
                    switch (_state)
                    {
                    case TriggerState::Down:
                        return inputManager->IsKeyDown(_val);
                    case TriggerState::Held:
                        return inputManager->IsKeyHeld(_val);
                    case TriggerState::Released:
                        return inputManager->IsKeyUp(_val);
                    }
                }
                return false;
            }, _input);
        }
    };
}

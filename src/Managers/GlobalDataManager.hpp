/*
** EPITECH PROJECT, 2024
** RType
** File description:
** SystemManager Class
*/

#ifndef ECS_GLOBAL_DATA_MANAGER_HPP_
    #define ECS_GLOBAL_DATA_MANAGER_HPP_

    #include <memory>
    #include <string>
    #include <functional>
    #include <any>

    namespace ECS
    {
        /**
        * Responsible for storing and sending global variables to allow communication between scripts
        * 
        * The variables can be of any type
        *
        */
        class GlobalDataManager {

            public:
                GlobalDataManager();
                ~GlobalDataManager();

                /**
                * Sets a variable of any type at an index
                * @tparam Variable type
                * 
                * @warning It should be called like this: set<VariableType>(index, value)
                *
                */
                template <typename T>
                void set(const std::string &index, const T& value) {
                    _globalVariables[index] = value;
                }

                /**
                * Returns a variable of any type at an index
                * @tparam Variable type
                *
                * @warning It should be called like this: get<VariableType>(index)
                *
                * @return Variable of type VariableType
                *
                */
                template <typename T>
                T get(const std::string &index) {
                    if (_globalVariables.find(index) != _globalVariables.end()) {
                        const std::any &value = _globalVariables[index];
                        if (value.type() == typeid(T)) {
                            return std::any_cast<T>(value); // Safe to cast if types match
                        }
                    }
                    return T();
                }

            private:
                std::unordered_map<std::string, std::any> _globalVariables;

        };
    }

#endif
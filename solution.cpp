#pragma once
#include <queue>
#include <string>
#include <unordered_set>
#include <vector>
// You are NOT allowed to add any headers
// without the permission of TAs.
namespace Grammar {
class NFA;
NFA MakeStar(const char &character);
NFA MakePlus(const char &character);
NFA MakeQuestion(const char &character);
NFA Concatenate(const NFA &nfa1, const NFA &nfa2);
NFA Union(const NFA &nfa1, const NFA &nfa2);
NFA MakeSimple(const char &character);
/*!
    \brief This class is used to store the type of the transition.
    \details You can use it like this:
    \code
        TransitionType type = TransitionType::Epsilon;
        TransitionType type2 = TransitionType::a;
        TransitionType type3 = TransitionType::b;
    \endcode
*/
enum class TransitionType { Epsilon, a, b };
struct Transition
{
    /*!
        \brief value is used to store which character to match.
    */
    TransitionType type;
    /*!
        \brief This is used to store which node the transition is going to.
    */
    int to;
    Transition(TransitionType type, int to) : type(type), to(to) {}
};

class NFA
{
  private:
    /*!
        \brief This is used to store the start state of the NFA.
    */
    int start;
    /*!
        \brief This is used to store the end state of the NFA.
    */
        std::unordered_set<int> ends;
    /*!
        \brief This is used to store the transitions of the NFA.
        \details For example, transitions[3] stores all the transitions beginning
        with \details state 3.
    */
    std::vector<std::vector<Transition>> transitions;

  public:
    NFA() = default;
    ~NFA() = default;
    /*!
        \brief Get the epsilon closure of a state.
        \param state The state to get the epsilon closure of.
        \return The epsilon closure of the state.
    */
    std::unordered_set<int> GetEpsilonClosure(std::unordered_set<int> states) const
    {
        std::unordered_set<int> closure;
        std::queue<int> queue;
        for (const auto &state : states)
        {
            if (closure.find(state) != closure.end())
                continue;
            queue.push(state);
            closure.insert(state);
        }
        while (!queue.empty())
        {
            int current = queue.front();
            queue.pop();
            for (const auto &transition : transitions[current])
            {
                if (transition.type == TransitionType::Epsilon)
                {
                    if (closure.find(transition.to) == closure.end())
                    {
                        queue.push(transition.to);
                        closure.insert(transition.to);
                    }
                }
            }
        }
        return closure;
    }
    /*!
        \brief Advance the NFA to the next states.
        \param current_states The current states of the NFA.
        \param character The character to match.
        \return The next states of the NFA.
    */
    std::unordered_set<int> Advance(std::unordered_set<int> current_states, char character) const
    {
        // TODO:
        std::unordered_set<int> states1 = GetEpsilonClosure(current_states), states2, closure;
        // std::cout << "states1: ";
        for(int current : states1)
        {
            // std::cout << current << ' ';
            for(const auto &transition : transitions[current])
            {
                if(character == 'a' && transition.type == TransitionType::a && states2.find(transition.to) == states2.end())
                    states2.insert(transition.to);
                if(character == 'b' && transition.type == TransitionType::b && states2.find(transition.to) == states2.end())
                    states2.insert(transition.to);
            }
        }
        // std::cout << std::endl << "states2: ";
        // for(int current : states2)
        //     std::cout << current << ' ';
        // std::cout << std::endl;
        closure = GetEpsilonClosure(states2);
        // std::cout << "closure: ";
        // for(int current: closure)
        //     std::cout << current << ' ';
        // std::cout << std::endl;
        return closure;
    }

    /*!
        \brief Check if a state is accepted.
        \param state The state to check.
        \return true if the state is accepted, false otherwise.
    */
    bool IsAccepted(int state) const { return ends.find(state) != ends.end(); }

    /*!
        \brief Return the start state.
        \return The start state.
    */

    int GetStart() const { return start; }

    friend NFA MakeStar(const char &character);
    friend NFA MakePlus(const char &character);
    friend NFA MakeQuestion(const char &character);
    friend NFA MakeSimple(const char &character);
    friend NFA Concatenate(const NFA &nfa1, const NFA &nfa2);
    friend NFA Union(const NFA &nfa1, const NFA &nfa2);
};

class RegexChecker
{
  private:
    /*!
        \brief This is used to store the regex string.
    */
    NFA nfa;

  public:
    enum State { plus, star, question, simple};
    /*!
        \brief To check if the string is accepted by the regex.
        \param str The string to be checked.
        \return true if the string is accepted by the regex, false otherwise.
    */
    bool Check(const std::string &str) const
    {
        // TODO:
        State state;
        int point = 0;
        char character;
        std::unordered_set<int> current_states, temp;
        current_states.insert(nfa.GetStart());
        while(point < str.length())
        {
            character = str[point];
            if(character != '|')
            {
                if(point + 1 < str.length())
                {
                    switch(str[point + 1])
                    {
                        case '+': state = State::plus; point++; break;
                        case '*': state = State::star; point++; break;
                        case '?': state = State::question; point++; break;
                        default: state = State::simple;
                    }
                }
                else
                    state = State::simple;
                switch(state)
                {
                    case State::plus:
                    {
                        current_states = nfa.Advance(current_states, character);
                        std::queue<int> queue;
                        for(int current : current_states)
                        queue.push(current);
                        int current;
                        while(!queue.empty())
                        {
                            current = queue.front();
                            queue.pop();
                            temp.clear();
                            temp.insert(current);
                            temp = nfa.Advance(temp, character);
                            for(int closure : temp)
                                if(current_states.find(closure) != current_states.end())
                                {
                                    current_states.insert(closure);
                                    queue.push(closure);
                                }
                        }
                        break;
                    }
                    case State::question:
                    {
                        temp = nfa.Advance(current_states, character);
                        for(int closure : temp)
                            current_states.insert(closure);
                        break;
                    }
                    case State::star:
                    {
                        std::queue<int> queue;
                        for(int current : current_states)
                            queue.push(current);
                        int current;
                        while(!queue.empty())
                        {
                            current = queue.front();
                            queue.pop();
                            temp.clear();
                            temp.insert(current);
                            temp = nfa.Advance(temp, character);
                            for(int closure : temp)
                                if(current_states.find(closure) != current_states.end())
                                {
                                    current_states.insert(current);
                                    queue.push(current);
                                }
                        }
                        break;
                    }
                    case State::simple:
                        current_states = nfa.Advance(current_states, character);
                }
            }
            else
            {
                bool check = false;
                for(int end_state : current_states)
                    if(nfa.IsAccepted(end_state))
                    {
                        check = true;
                        break;
                    }
                if(!check)
                    return false;
                current_states.clear();
                current_states.insert(nfa.GetStart());
            }
            point++;
        }
        for(int end_state : current_states)
            if(nfa.IsAccepted(end_state))
                return true;
        return false;
    }
    /*!
        \brief This is used to build the NFA from the regex string.
    */
    RegexChecker(const std::string &regex)
    {
        // TODO:
        State state;
        int point = 0;
        char character;
        std::vector<NFA> nfas;
        nfas.push_back(NFA());
        int count = 1;
        while(point < regex.length())
        {
            if(regex[point] == '|')
            {
                nfas.push_back(NFA());
                count++;
            }
            else
            {
                character = regex[point];
                if(point + 1 < regex.length())
                    switch(regex[point + 1])
                    {
                        case '+': state = State::plus; point++; break;
                        case '*': state = State::star; point++; break;
                        case '?': state = State::question; point++; break;
                        default: state = State::simple;
                    }
                else
                    state = State::simple;
                switch(state)
                {
                    case State::plus: nfas[count - 1] = Concatenate(nfas[count - 1], MakePlus(character)); break;
                    case State::star: nfas[count - 1] = Concatenate(nfas[count - 1], MakeStar(character)); break;
                    case State::question: nfas[count - 1] = Concatenate(nfas[count - 1], MakeQuestion(character)); break;
                    case State::simple: nfas[count - 1] = Concatenate(nfas[count - 1], MakeSimple(character));
                }
            }
            point++;
        }
        nfa = nfas[0];
        for(int i = 1; i < count; i++)
            nfa = Union(nfa, nfas[i]);
    }
};

/*!
  \brief Return a NFA to match a* or b*.
  \param character The character to match.
  \details This function will create a NFA that matches a* or b*.
*/
NFA MakeStar(const char &character) {
  NFA nfa;
  nfa.start = 0;
  nfa.ends.insert(0);
  nfa.transitions.push_back(std::vector<Transition>());
  if (character == 'a') {
    nfa.transitions[0].push_back({TransitionType::a, 0});
  } else {
    nfa.transitions[0].push_back({TransitionType::b, 0});
  }
  return nfa;
}
/*!
  \brief Return a NFA to match a+ or b+.
  \param character The character to match.
  \details This function will create a NFA that matches a+ or b+.
*/
NFA MakePlus(const char &character) {
    // TODO:
    NFA nfa;
    nfa.start = 0;
    nfa.ends.insert(1);
    nfa.transitions.push_back(std::vector<Transition>());
    nfa.transitions.push_back(std::vector<Transition>());
    if(character == 'a')
    {
        nfa.transitions[0].push_back({TransitionType::a, 1});
        nfa.transitions[1].push_back({TransitionType::a, 1});
    }
    else
    {
        nfa.transitions[0].push_back({TransitionType::b, 1});
        nfa.transitions[1].push_back({TransitionType::b, 1});
    }
    return nfa;
}
/*!
  \brief Return a NFA to match a? or b?.
  \param character The character to match.
  \details This function will create a NFA that matches a? or b?.
*/
NFA MakeQuestion(const char &character)
{
    // TODO:
    NFA nfa;
    nfa.start = 0;
    nfa.ends.insert(1);
    nfa.transitions.push_back(std::vector<Transition>());
    nfa.transitions.push_back(std::vector<Transition>());
    nfa.transitions[0].push_back({TransitionType::Epsilon, 1});
    if(character == 'a')
        nfa.transitions[0].push_back({TransitionType::a, 1});
    else
        nfa.transitions[0].push_back({TransitionType::b, 1});
    return nfa;
}

/*!
  \brief Return a NFA to match ...(the first part) ...(the second part).
  \param nfa1 The first NFA to match, for example, it is a.
  \param nfa2 The second NFA to match, for example, it is b.
  \details This function will create a NFA that matches ab.
*/
NFA Concatenate(const NFA &nfa1, const NFA &nfa2) {
    // TODO:
    if(nfa1.transitions.empty())
        return nfa2;
    NFA nfa;
    nfa.start = 0;
    int middle = nfa1.transitions.size() - 1;
    int size1 = nfa1.transitions.size();
    int size2 = nfa2.transitions.size();
    for(int i = 0; i < size1 + size2 - 1; i++)
        nfa.transitions.push_back(std::vector<Transition>());
    for(int i = 0; i < size1; i++)
        nfa.transitions[i] = nfa1.transitions[i];
    for(int temp : nfa2.ends)
        nfa.ends.insert(temp + middle);
    for(int i = 0; i < size2; i++)
        for(auto it = nfa2.transitions[i].begin(); it != nfa2.transitions[i].end(); it++)
            nfa.transitions[i + middle].push_back({it->type, it->to + middle});
    return nfa;
}
/*!
  \brief Return a NFA to match ... | ...
  \param nfa1 The first NFA to match, for example, it is a.
  \param nfa2 The second NFA to match, for example, it is b.
  \details This function will create a NFA that matches a|b.
*/
NFA Union(const NFA &nfa1, const NFA &nfa2) {
    // TODO:
    NFA nfa;
    nfa.start = 0;
    int middle = nfa1.transitions.size() - 1;
    int size1 = nfa1.transitions.size();
    int size2 = nfa2.transitions.size();
    for(int i = 0; i < size1 + size2 - 1; i++)
        nfa.transitions.push_back(std::vector<Transition>());
    for(int i = 0; i < size1; i++)
        nfa.transitions[i] = nfa1.transitions[i];
    for(int i = 0; i < size2; i++)
        for(Transition transition : nfa2.transitions[i])
            if(i == 0)
                nfa.transitions[i].push_back({transition.type, transition.to + middle});
            else
                nfa.transitions[i + middle].push_back({transition.type, transition.to + middle});
    for(int end : nfa1.ends)
        nfa.ends.insert(end);
    for(int end : nfa2.ends)
        if(end == 0)
            nfa.ends.insert(end);
        else
            nfa.ends.insert(end + middle);
    return nfa;
}

/*!
  \brief Return a NFA to match a, or return a NFA to match b.
  \param character The character to match.
  \return The required NFA.
*/
NFA MakeSimple(const char &character) {
    // TODO:
    NFA nfa;
    nfa.ends.insert(1);
    nfa.start = 0;
    nfa.transitions.push_back(std::vector<Transition>());
    nfa.transitions.push_back(std::vector<Transition>());
    if(character == 'a')
        nfa.transitions[0].push_back({TransitionType::a, 1});
    else
        nfa.transitions[0].push_back({TransitionType::b, 1});
    return nfa;
}
} // namespace Grammar
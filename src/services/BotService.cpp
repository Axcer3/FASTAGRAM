#include "services/BotService.h"

#include <vector>

#include "core/TextUtil.h"

std::string BotService::reply(const std::string& userText) {
    std::string t = TextUtil::lower(userText);
    auto has = [&](const char* word) { return t.find(word) != std::string::npos; };
    static const std::vector<std::string> prompts = {
        "Nice! Tell me a bit more. What part of that did you enjoy most?",
        "Let's practise: how would you explain your final-year project in two sentences?",
        "Interview question: describe a time you solved a hard bug. What did you try first?",
        "What are you studying this semester, and which course is the most fun?",
        "Imagine you are meeting a new classmate. How would you introduce yourself?",
        "Good answer. Can you give a concrete example?"};
    ++turn_;
    if (has("hello") || has("hi ") || t == "hi" || has("salam") || has("hey"))
        return "Hi! I'm FAST Buddy, your practice partner. Want to try an interview question or an introduction?";
    if (has("interview"))
        return "Great, let's rehearse. First question: why should we hire you for this internship?";
    if (has("introduce") || has("intro"))
        return "Go ahead: say your name, your degree, one project you're proud of and one hobby.";
    if (has("exam") || has("quiz") || has("viva"))
        return "Exams can be stressful. Start by listing the three topics you feel least sure about.";
    if (has("thank"))
        return "Anytime! Keep practising - it gets easier.";
    if (has("bye"))
        return "Bye for now! Come back whenever you want to practise.";
    if (has("?"))
        return "Good question! What do you think the answer is? Try explaining it in your own words.";
    return prompts[static_cast<std::size_t>(turn_) % prompts.size()];
}

#include "services/SampleData.h"

#include "models/EventPost.h"
#include "models/LostFoundPost.h"
#include "models/NoticePost.h"
#include "models/PhotoPost.h"
#include "models/PollPost.h"
#include "models/CarouselPost.h"
#include "models/TextPost.h"
#include "services/Services.h"

void SampleData::seed(Services& s) {
    const std::string pw = "password1";
    s.users().signUp("Student", "alice", "Alice Khan", pw, "22K-4001");
    s.users().signUp("Student", "bilal", "Bilal Ahmed", pw, "23K-0123");
    s.users().signUp("Student", "sara", "Sara Malik", pw, "21L-5566");
    s.users().signUp("Faculty", "drahmed", "Dr. Ahmed Raza", pw, "Computer Science");
    s.users().signUp("Society", "acm_fast", "ACM FAST", pw, "Technology");

    Account* alice = s.users().byUsername("alice");
    Account* bilal = s.users().byUsername("bilal");
    Account* sara = s.users().byUsername("sara");
    Account* ahmed = s.users().byUsername("drahmed");
    Account* acm = s.users().byUsername("acm_fast");
    if (!alice || !bilal || !sara || !ahmed || !acm) return;
    alice->setBio("BS(CS) - coffee, code and campus sunsets.");
    bilal->setBio("Photography society member. #fastnuces");
    sara->setBio("Private account - request to follow.");
    sara->setPrivate(true);
    s.users().save();

    s.follows().follow(alice->id(), bilal->id());
    s.follows().follow(alice->id(), ahmed->id());
    s.follows().follow(alice->id(), acm->id());
    s.follows().follow(bilal->id(), alice->id());
    s.follows().follow(bilal->id(), acm->id());
    s.follows().follow(alice->id(), sara->id());   // sara is private: this becomes a request
    s.follows().accept(sara->id(), alice->id());
    s.follows().follow(sara->id(), alice->id());

    Time now = Time::now();
    auto aged = [&](std::unique_ptr<Post> p, long long minutesAgo) {
        p->setCreatedAt(now.plusMinutes(-minutesAgo));
        return p;
    };
    Post* sunset = s.posts().publish(aged(
        std::make_unique<PhotoPost>(bilal->id(), "Sunset over the cricket ground #fastnuces #sunset", "gen:3"), 180));
    s.posts().publish(aged(std::make_unique<CarouselPost>(bilal->id(), "Orientation week highlights #fastnuces",
                                                          std::vector<std::string>{"gen:5", "gen:8", "gen:11"}), 600));
    Post* poll = s.posts().publish(aged(
        std::make_unique<PollPost>(alice->id(), "Best place to study on campus? #fastnuces",
                                   std::vector<std::string>{"Library", "Cafeteria", "CS lawn", "Lab"}), 90));
    s.posts().publish(aged(std::make_unique<TextPost>(alice->id(), "Finished my OOP semester project. FASTagram, here we come! #oop #cpp", 4), 40));
    s.posts().publish(aged(std::make_unique<EventPost>(acm->id(), "Hackathon 2026 kick-off #hackathon", "Main Auditorium",
                                                      now.plusDays(2)), 300));
    s.posts().publish(aged(std::make_unique<NoticePost>(ahmed->id(), "Midterm viva schedule is on the notice board. Check your slot. #cs", "BS(CS) Sem 3", true), 120));
    s.posts().publish(aged(std::make_unique<LostFoundPost>(sara->id(), "Blue water bottle left near the lab.", "Water bottle",
                                                         "CS Lab 2", true), 200));
    s.posts().publish(aged(std::make_unique<PhotoPost>(bilal->id(), "Street food after class #foodie", "gen:14"), 1500));

    if (sunset) {
        s.posts().toggleLike(sunset->id(), alice->id());
        s.posts().toggleLike(sunset->id(), sara->id());
        s.comments().add(sunset->id(), alice->id(), 0, "This is stunning! Which lens?");
    }
    if (poll) {
        s.posts().vote(poll->id(), bilal->id(), 0);
        s.posts().vote(poll->id(), alice->id(), 2);
        s.comments().add(poll->id(), bilal->id(), 0, "Library, obviously. #quiet");
    }
    s.stories().add(bilal->id(), "gen:20", "Golden hour again");
    s.stories().add(acm->id(), "gen:22", "Hackathon registrations open!");
    s.messages().sendText(bilal->id(), alice->id(), "Hey! Did you finish the OOP assignment?");
    s.groups().create("DSA Revision", "CS2001", alice->id());
    s.groups().join(1, bilal->id());
    s.groups().post(1, alice->id(), "Meeting tomorrow 3pm in the library. Bring your notes.");
    s.saveAll();
}

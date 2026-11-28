#pragma once
#include "ui/AppContext.h"

// What a person can do with a post, shared by the feed card, the detail screen and the grids:
// the context menu (I6), sharing (I4), reporting (I5), saving into collections (P8) and delete with undo (I7).
class PostActions {
public:
    static void menu(AppContext& ctx, int postId);
    static void share(AppContext& ctx, int postId);
    static void report(AppContext& ctx, int postId);
    static void saveToCollection(AppContext& ctx, int postId);
    static void toggleSave(AppContext& ctx, int postId);
    static void confirmDelete(AppContext& ctx, int postId);

private:
    static void toastResult(AppContext& ctx, const Result& r);
};

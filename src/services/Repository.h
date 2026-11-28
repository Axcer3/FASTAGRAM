#pragma once
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <functional>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "core/BinaryReader.h"
#include "core/BinaryWriter.h"
#include "core/DataFileError.h"

// Missing: the file does not exist yet. A damaged file throws DataFileError.
enum class RepoStatus { Ok, Missing };

// Owns every record of one model type and persists them in a binary object file.
//
// File layout:   "FTG1" | int version | int count | records...
// Record layout: int typeTag | int payloadSize | payload(int id + the object's own fields)
//
// The factory turns a type tag back into the right concrete subclass, so a
// single file can hold Photo, Poll and Event posts side by side. Unknown tags
// are skipped using the stored size, which keeps old programs readable.
template <class T>
class Repository {
public:
    using Factory = std::function<std::unique_ptr<T>(int)>;
    static constexpr int kVersion = 1;

    Repository(std::string path, Factory factory) : path_(std::move(path)), factory_(std::move(factory)) {}

    RepoStatus load() {
        items_.clear();
        nextId_ = 1;
        std::ifstream f(path_, std::ios::binary);
        if (!f) return RepoStatus::Missing;
        char magic[4] = {0, 0, 0, 0};
        f.read(magic, 4);
        if (f.gcount() != 4 || std::string(magic, 4) != "FTG1") throw DataFileError(path_, "wrong or missing FTG1 header");
        BinaryReader r(f);
        int version = r.readInt();
        int count = r.readInt();
        if (!r.good() || version != kVersion || count < 0) throw DataFileError(path_, "unsupported version or bad record count");
        for (int i = 0; i < count; ++i) {
            int tag = r.readInt();
            int size = r.readInt();
            if (!r.good() || size < 0 || size > 64 * 1024 * 1024) throw DataFileError(path_, "record header is damaged");
            std::string payload(static_cast<std::size_t>(size), '\0');
            if (size > 0) f.read(&payload[0], size);
            if (f.gcount() != size) throw DataFileError(path_, "file ends in the middle of a record");
            std::unique_ptr<T> item = factory_(tag);
            if (!item) continue;  // unknown type: skipped thanks to the size field
            std::istringstream ps(payload, std::ios::binary);
            BinaryReader pr(ps);
            int id = pr.readInt();
            item->setId(id);
            item->read(pr);
            if (!pr.good()) continue;  // damaged record: drop it, keep the rest
            nextId_ = std::max(nextId_, id + 1);
            items_.push_back(std::move(item));
        }
        return RepoStatus::Ok;
    }

    bool save() const {
        std::error_code ec;
        std::filesystem::path p(path_);
        if (p.has_parent_path()) std::filesystem::create_directories(p.parent_path(), ec);
        std::string tmp = path_ + ".tmp";
        {
            std::ofstream f(tmp, std::ios::binary | std::ios::trunc);
            if (!f) return false;
            f.write("FTG1", 4);
            BinaryWriter w(f);
            w.writeInt(kVersion).writeInt(static_cast<int>(items_.size()));
            for (const auto& item : items_) {
                std::ostringstream ps(std::ios::binary);
                BinaryWriter pw(ps);
                pw.writeInt(item->id());
                item->write(pw);
                std::string payload = ps.str();
                w.writeInt(item->typeTag()).writeInt(static_cast<int>(payload.size()));
                f.write(payload.data(), static_cast<std::streamsize>(payload.size()));
            }
            if (!f) return false;
        }
        std::filesystem::rename(tmp, path_, ec);
        if (ec) {  // some platforms refuse to rename over an existing file
            std::filesystem::remove(path_, ec);
            std::filesystem::rename(tmp, path_, ec);
        }
        return !ec;
    }

    // Takes ownership. Items that already carry an id (restored after "undo") keep it.
    T* add(std::unique_ptr<T> item) {
        if (item->id() == 0) item->setId(nextId_);
        nextId_ = std::max(nextId_, item->id() + 1);
        items_.push_back(std::move(item));
        return items_.back().get();
    }

    T* find(int id) const {
        for (const auto& it : items_)
            if (it->id() == id) return it.get();
        return nullptr;
    }

    std::unique_ptr<T> take(int id) {  // removes and hands the object back to the caller
        for (std::size_t i = 0; i < items_.size(); ++i)
            if (items_[i]->id() == id) {
                std::unique_ptr<T> out = std::move(items_[i]);
                items_.erase(items_.begin() + static_cast<long>(i));
                return out;
            }
        return nullptr;
    }

    bool remove(int id) { return take(id) != nullptr; }

    template <class Pred>
    int removeIf(Pred pred) {
        std::size_t before = items_.size();
        items_.erase(std::remove_if(items_.begin(), items_.end(),
                                    [&](const std::unique_ptr<T>& p) { return pred(*p); }),
                     items_.end());
        return static_cast<int>(before - items_.size());
    }

    std::vector<std::unique_ptr<T>>& items() { return items_; }
    const std::vector<std::unique_ptr<T>>& items() const { return items_; }
    std::size_t size() const { return items_.size(); }
    const std::string& path() const { return path_; }

private:
    std::string path_;
    Factory factory_;
    std::vector<std::unique_ptr<T>> items_;
    int nextId_ = 1;
};

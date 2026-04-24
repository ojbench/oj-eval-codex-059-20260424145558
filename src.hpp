// Implementation for Problem 059 - OJ 的继承与派生
#include <iostream>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <string>

class BaseJudger {
public:
    BaseJudger(size_t time_limit, size_t memory_limit, const char *answer)
        : answer_(nullptr), time_limit_(time_limit), memory_limit_(memory_limit), score_(0) {
        if (answer) {
            size_t n = std::strlen(answer);
            answer_ = new char[n + 1];
            std::memcpy(answer_, answer, n + 1);
        } else {
            answer_ = new char[1];
            answer_[0] = '\0';
        }
    }

    virtual void Submit(size_t time, size_t memory, const char *output) = 0;

    size_t GetScore() const { return score_; }

    virtual ~BaseJudger() {
        delete[] answer_;
    };

protected:
    char *answer_;
    const size_t time_limit_;
    const size_t memory_limit_;
    size_t score_;

    virtual bool CheckAnswer(const char *output) const {
        return std::strcmp(answer_, output) == 0;
    }
};


class OIJudger : public BaseJudger {
public:
    OIJudger(size_t time_limit, size_t memory_limit, const char *answer)
        : BaseJudger(time_limit, memory_limit, answer), submitted_(false) {}

    void Submit(size_t time, size_t memory, const char *output) override {
        if (submitted_) {
            // Multiple submissions lead to zero score
            score_ = 0;
            return;
        }
        submitted_ = true;

        if (time <= time_limit_ && memory <= memory_limit_ && CheckAnswerOI(output)) {
            score_ = 100;
        } else {
            score_ = 0;
        }
    }

private:
    bool submitted_;

    static void rstrip_inplace(std::string &s) {
        size_t i = s.size();
        while (i > 0 && (s[i - 1] == ' ')) {
            --i;
        }
        s.resize(i);
    }

    static std::string normalize_lines_ignore_trailing_spaces(const char *text) {
        // Split by '\n', trim trailing spaces of each line, then join with '\n'
        std::string src = text ? std::string(text) : std::string();
        std::string out;
        out.reserve(src.size());
        std::string line;
        for (size_t i = 0; i < src.size(); ++i) {
            char c = src[i];
            if (c == '\n') {
                rstrip_inplace(line);
                out.append(line);
                out.push_back('\n');
                line.clear();
            } else {
                line.push_back(c);
            }
        }
        // handle last line if not ending with newline
        rstrip_inplace(line);
        out.append(line);
        return out;
    }

    bool CheckAnswerOI(const char *output) const {
        std::string a = normalize_lines_ignore_trailing_spaces(answer_);
        std::string b = normalize_lines_ignore_trailing_spaces(output);
        return a == b;
    }
};

class ICPCJudger : public BaseJudger {
public:
    ICPCJudger(size_t time_limit, size_t memory_limit, const char *answer)
        : BaseJudger(time_limit, memory_limit, answer) {}

    void Submit(size_t time, size_t memory, const char *output) override {
        size_t current = 0;
        if (time <= time_limit_ && memory <= memory_limit_ && CheckAnswer(output)) {
            current = 100;
        } else {
            current = 0;
        }
        if (current > score_) score_ = current;
    }
};

class SpacialJudger : public BaseJudger {
public:
    SpacialJudger(size_t time_limit, size_t memory_limit,
                  size_t full_score_time, size_t full_score_memory,
                  const char *answer)
        : BaseJudger(time_limit, memory_limit, answer),
          full_score_time_(full_score_time), full_score_memory_(full_score_memory) {}

    void Submit(size_t time, size_t memory, const char *output) override {
        size_t current = 0;
        if (CheckAnswer(output)) {
            long tscore = compute_score(time, full_score_time_, time_limit_);
            long mscore = compute_score(memory, full_score_memory_, memory_limit_);
            if (tscore < 0) tscore = 0;
            if (mscore < 0) mscore = 0;
            current = static_cast<size_t>((tscore * mscore) / 100);
        } else {
            current = 0;
        }
        if (current > score_) score_ = current;
    }

private:
    size_t full_score_time_;
    size_t full_score_memory_;

    static long compute_score(size_t x, size_t full_score_bound, size_t zero_bound) {
        if (x <= full_score_bound) return 100;
        if (x >= zero_bound) return 0;
        // linear from (full_score_bound, 100) to (zero_bound, 0)
        // score = floor( 100 * (zero_bound - x) / (zero_bound - full_score_bound) )
        size_t denom = (zero_bound - full_score_bound);
        return static_cast<long>((100ull * (zero_bound - x)) / denom);
    }
};

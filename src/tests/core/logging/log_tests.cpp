#include "logging/log.h"
#include "logging/sink.h"
#include <gtest/gtest.h>
#include <memory>
#include <vector>

namespace
{
struct LogEntry
{
    ELogLevel level;
    std::string message;
};

class TestSink : public ILogSink
{
public:
    TestSink(bool valid = true, bool* called = nullptr)
        : is_valid(valid)
        , was_called(called)
    {
    }
    virtual bool IsValid() const override
    {
        return is_valid;
    }

    virtual void Log(const ELogLevel level, const char* message) override
    {
        entries.push_back({ level, message });
        if (was_called)
        {
            *was_called = true;
        }
    }

    std::vector<LogEntry> entries;

private:
    bool is_valid;
    bool* was_called;
};

class LogTest : public testing::Test
{
protected:
    CLogger logger;
};
}

TEST_F(LogTest, LogLevelToString)
{
    const std::string log = LogLevelToString(ELogLevel::Log);
    EXPECT_EQ(log, "Log");

    const std::string warning = LogLevelToString(ELogLevel::Warning);
    EXPECT_EQ(warning, "Warning");

    const std::string error = LogLevelToString(ELogLevel::Error);
    EXPECT_EQ(error, "Error");

    const std::string fatal = LogLevelToString(ELogLevel::Fatal);
    EXPECT_EQ(fatal, "Fatal");
}

TEST_F(LogTest, ValidSinkReceivesFormattedMessage)
{
    std::unique_ptr<TestSink> sink = std::make_unique<TestSink>();
    TestSink* sink_ptr = sink.get();
    logger.RegisterSink(std::move(sink));
    logger.BasicLog(ELogLevel::Warning, "Hello %s %d", "zeno", 42);

    ASSERT_EQ(sink_ptr->entries.size(), 1);
    EXPECT_EQ(sink_ptr->entries[0].level, ELogLevel::Warning);
    EXPECT_EQ(sink_ptr->entries[0].message, "Hello zeno 42");
}

TEST_F(LogTest, InvalidSinkIsNotRegistered)
{
    bool was_called = false;
    logger.RegisterSink(std::make_unique<TestSink>(false, &was_called));
    logger.BasicLog(ELogLevel::Log, "This should not be logged!");
    EXPECT_FALSE(was_called);
}

TEST_F(LogTest, NullSinkDoesNotCrash)
{
    EXPECT_NO_THROW(logger.RegisterSink(nullptr));
}

TEST_F(LogTest, MultipleSinks)
{
    const ELogLevel expected_log_level = ELogLevel::Log;
    const std::string expected_log_message = "Broadcast...";

    std::unique_ptr<TestSink> sink1 = std::make_unique<TestSink>();
    TestSink* sink_ptr1 = sink1.get();
    logger.RegisterSink(std::move(sink1));

    std::unique_ptr<TestSink> sink2 = std::make_unique<TestSink>();
    TestSink* sink_ptr2 = sink2.get();
    logger.RegisterSink(std::move(sink2));

    logger.BasicLog(expected_log_level, expected_log_message.c_str());

    ASSERT_EQ(sink_ptr1->entries.size(), 1);
    EXPECT_EQ(sink_ptr1->entries[0].level, expected_log_level);
    EXPECT_EQ(sink_ptr1->entries[0].message, expected_log_message);

    ASSERT_EQ(sink_ptr2->entries.size(), 1);
    EXPECT_EQ(sink_ptr2->entries[0].level, expected_log_level);
    EXPECT_EQ(sink_ptr2->entries[0].message, expected_log_message);
}

TEST_F(LogTest, LongMessageIsTruncatedSafely)
{
    std::unique_ptr<TestSink> sink = std::make_unique<TestSink>();
    TestSink* sink_ptr = sink.get();
    logger.RegisterSink(std::move(sink));

    const std::string long_message(2000, 'A');
    EXPECT_NO_THROW(logger.BasicLog(ELogLevel::Fatal, long_message.c_str()));

    ASSERT_EQ(sink_ptr->entries.size(), 1);
    EXPECT_EQ(sink_ptr->entries[0].level, ELogLevel::Fatal);
    EXPECT_EQ(sink_ptr->entries[0].message.size(), 1023);
}

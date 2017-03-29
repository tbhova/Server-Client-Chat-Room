#include <gtest/gtest.h>
#include <gmock/gmock-matchers.h>

#include <QSignalSpy>

#include "messageparser.h"

using namespace testing;

class MessageParserTest : public ::testing::Test {
protected:
    MessageParser *parser = new MessageParser();

    QSignalSpy* getSpy(const QString name) {
        for (QMap<QString, QSignalSpy*>::const_iterator it = spyMap.begin(); it != spyMap.end(); ++it) {
            if (it.key() == name) {
                return it.value();
            }
        }
        return NULL;
    }

    QList<QSignalSpy*> getOtherSpies(const QString name) {
        QList<QSignalSpy*> spies;
        for (QMap<QString, QSignalSpy*>::const_iterator it = spyMap.begin(); it != spyMap.end(); ++it) {
            if (it.key() != name) {
                spies.append(it.value());
            }
        }
        return spies;
    }

    void assertCalled(QSignalSpy* spy) {
        ASSERT_TRUE(spy != NULL);
        ASSERT_EQ(spy->count(), 1);
    }

    void assertOthersNotCalled(QList<QSignalSpy*> spies) {
        ASSERT_FALSE(spies.isEmpty());
        foreach (QSignalSpy* spy, spies) {
            ASSERT_EQ(spy->count(), 0);
        }
    }

private:
    QMap<QString, QSignalSpy*> spyMap;

public:
    MessageParserTest() {
        // Set up signal spy listeners
        spyMap["whoSpy"] = new QSignalSpy(parser, &MessageParser::listClients);
        spyMap["nameSpy"] = new QSignalSpy(parser, &MessageParser::nameChanged);
        spyMap["shutDownSpy"] = new QSignalSpy(parser, &MessageParser::shutDownAll);
        spyMap["broadcastSpy"] = new QSignalSpy(parser, &MessageParser::broadcastMessage);
        spyMap["sendMessageSpy"] = new QSignalSpy(parser, &MessageParser::sendMessage);
        spyMap["invalidSpy"] = new QSignalSpy(parser, &MessageParser::invalidOption);
    }

    ~MessageParserTest() {
        delete parser;
        foreach (QSignalSpy* spy, spyMap) {
            delete spy;
        }
    }
};

TEST_F(MessageParserTest, TestEmptyAndNull) {
    parser->parseMessage("", 21);
    parser->parseMessage(NULL, 41);
}

TEST_F(MessageParserTest, TestWho) {
    // Code that triggers signal
    parser->parseMessage("/who", 22);

    QSignalSpy* spy = getSpy("whoSpy");
    QList<QSignalSpy*> spies = getOtherSpies("whoSpy");

    ASSERT_NO_FATAL_FAILURE(assertCalled(spy));
    ASSERT_NO_FATAL_FAILURE(assertOthersNotCalled(spies));
}

TEST_F(MessageParserTest, TestNameChange) {
    parser->parseMessage("/name John Doe", 3);

    QSignalSpy* spy = getSpy("nameSpy");
    QList<QSignalSpy*> spies = getOtherSpies("nameSpy");

    ASSERT_NO_FATAL_FAILURE(assertCalled(spy));
    ASSERT_NO_FATAL_FAILURE(assertOthersNotCalled(spies));

    QString name = spy->takeFirst().at(0).toString();
    ASSERT_EQ(name, "John Doe");
}

TEST_F(MessageParserTest, TestShutDownPassword) {
    parser->parseMessage("/shutdown password with spaces", 4);

    QSignalSpy* spy = getSpy("shutDownSpy");
    QList<QSignalSpy*> spies = getOtherSpies("shutDownSpy");
    ASSERT_NO_FATAL_FAILURE(assertCalled(spy));
    ASSERT_NO_FATAL_FAILURE(assertOthersNotCalled(spies));

    QString password = spy->takeFirst().at(0).toString();
    ASSERT_EQ(password, "password with spaces");
}

TEST_F(MessageParserTest, TestBroadcast) {
    QString message = "This is a public service announcement";
    parser->parseMessage(message, 6);

    QSignalSpy* spy = getSpy("broadcastSpy");
    QList<QSignalSpy*> spies = getOtherSpies("broadcastSpy");
    ASSERT_NO_FATAL_FAILURE(assertCalled(spy));
    ASSERT_NO_FATAL_FAILURE(assertOthersNotCalled(spies));

    QString actualMessage = spy->takeFirst().at(0).toString();
    ASSERT_EQ(actualMessage, message);
}

TEST_F(MessageParserTest, TestSendMessage) {
    parser->parseMessage("/msg John For your eyes only", 10);

    QSignalSpy* spy = getSpy("sendMessageSpy");
    QList<QSignalSpy*> spies = getOtherSpies("sendMessageSpy");
    ASSERT_NO_FATAL_FAILURE(assertCalled(spy));
    ASSERT_NO_FATAL_FAILURE(assertOthersNotCalled(spies));

    QList<QVariant> arguments = spy->takeFirst();
    QString name = arguments.at(0).toString(), message = arguments.at(1).toString();

    ASSERT_EQ("John", name);
    ASSERT_EQ("For your eyes only", message);
}

TEST_F(MessageParserTest, TestInvalidOption) {
    parser->parseMessage("/invalid some message", 49);

    QSignalSpy* spy = getSpy("invalidSpy");
    QList<QSignalSpy*> spies = getOtherSpies("invalidSpy");
    ASSERT_NO_FATAL_FAILURE(assertCalled(spy));
    ASSERT_NO_FATAL_FAILURE(assertOthersNotCalled(spies));

    QString actualOption = spy->takeFirst().at(0).toString();
    ASSERT_EQ(actualOption, "/invalid");
}

TEST_F(MessageParserTest, TestInvalidNoOption) {
    parser->parseMessage("/", 92);

    QSignalSpy* spy = getSpy("invalidSpy");
    QList<QSignalSpy*> spies = getOtherSpies("invalidSpy");
    ASSERT_NO_FATAL_FAILURE(assertCalled(spy));
    ASSERT_NO_FATAL_FAILURE(assertOthersNotCalled(spies));

    QString actualOption = spy->takeFirst().at(0).toString();
    ASSERT_EQ(actualOption, "/");
}

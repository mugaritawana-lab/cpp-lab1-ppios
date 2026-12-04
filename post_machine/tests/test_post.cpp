#include "PostMachine.h"

#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>

TEST(TapeTest, ReadsWritesAndMoves) {
    Tape tape;
    EXPECT_FALSE(tape.read());
    tape.write(true);
    EXPECT_TRUE(tape.read());
    tape.moveRight();
    EXPECT_FALSE(tape.read());
    tape.moveLeft();
    EXPECT_TRUE(tape.read());
    tape.write(false);
    EXPECT_FALSE(tape.read());
    EXPECT_EQ(tape.headPosition(), 0);
    EXPECT_NE(tape.window(-1, 3).size(), 0u);
}

TEST(TapeTest, EqualityAndStream) {
    Tape first;
    first.write(true);
    Tape second = first;
    EXPECT_EQ(first, second);
    second.moveRight();
    EXPECT_NE(first, second);
    std::stringstream stream("101 1");
    Tape loaded;
    stream >> loaded;
    EXPECT_TRUE(stream.good() || stream.eof());
    EXPECT_TRUE(loaded.at(0));
    EXPECT_FALSE(loaded.at(1));
}

TEST(RuleTest, ParsingAndOutput) {
    std::stringstream stream("7 IF_MARKED 8 9");
    Rule rule;
    stream >> rule;
    EXPECT_EQ(rule.label, 7);
    EXPECT_EQ(rule.action, Rule::Action::IfMarked);
    EXPECT_EQ(rule.next, 8);
    EXPECT_EQ(rule.alternate, 9);
    std::stringstream output;
    output << rule;
    EXPECT_EQ(output.str(), "7 IF_MARKED 8 9");
    EXPECT_THROW(Rule::parseAction("UNKNOWN"), std::invalid_argument);
    EXPECT_EQ(Rule::actionName(Rule::Action::Halt), "HALT");
}

TEST(PostMachineTest, RuleManagement) {
    PostMachine machine;
    Rule rule{1, Rule::Action::Halt, 0, 0};
    machine.addRule(rule);
    EXPECT_EQ(machine.getRule(1), rule);
    EXPECT_THROW(machine.addRule(rule), std::invalid_argument);
    EXPECT_THROW(machine.addRule(Rule{0, Rule::Action::Halt, 0, 0}),
                 std::invalid_argument);
    EXPECT_FALSE(machine.removeRule(99));
    EXPECT_TRUE(machine.removeRule(1));
    EXPECT_THROW(machine.getRule(1), std::out_of_range);
    EXPECT_THROW(machine.setStartLabel(0), std::invalid_argument);
}

TEST(PostMachineTest, ExecutesAndHalts) {
    PostMachine machine;
    machine.addRule(Rule{1, Rule::Action::Mark, 2, 0});
    machine.addRule(Rule{2, Rule::Action::MoveRight, 3, 0});
    machine.addRule(Rule{3, Rule::Action::Halt, 0, 0});
    machine.setStartLabel(1);
    EXPECT_TRUE(machine.step());
    EXPECT_TRUE(machine.tape().at(0));
    EXPECT_TRUE(machine.step());
    EXPECT_EQ(machine.tape().headPosition(), 1);
    EXPECT_FALSE(machine.step());
    EXPECT_TRUE(machine.halted());
    EXPECT_FALSE(machine.step());
    EXPECT_EQ(machine.steps(), 3u);
}

TEST(PostMachineTest, ConditionalBranchAndErase) {
    PostMachine machine;
    machine.tape().write(true);
    machine.addRule(Rule{1, Rule::Action::IfMarked, 2, 3});
    machine.addRule(Rule{2, Rule::Action::Erase, 4, 0});
    machine.addRule(Rule{3, Rule::Action::Halt, 0, 0});
    machine.addRule(Rule{4, Rule::Action::Halt, 0, 0});
    machine.setStartLabel(1);
    machine.step();
    EXPECT_EQ(machine.getRule(2).action, Rule::Action::Erase);
    machine.step();
    EXPECT_FALSE(machine.tape().read());
    machine.step();
    EXPECT_TRUE(machine.halted());
}

TEST(PostMachineTest, LoadsProgramAndRunsWithLog) {
    std::stringstream input(
        "TAPE 000\nHEAD 0\nSTART 1\n"
        "RULE 1 MARK 2\nRULE 2 HALT\n");
    PostMachine machine;
    machine.load(input);
    std::stringstream log;
    machine.run(10, true, &log);
    EXPECT_TRUE(machine.halted());
    EXPECT_TRUE(machine.tape().at(0));
    EXPECT_NE(log.str().find("Step:"), std::string::npos);
    EXPECT_NE(machine.tape(), Tape{});
}

TEST(PostMachineTest, InvalidProgramsAndStepLimit) {
    PostMachine machine;
    std::stringstream bad("TAPE 00\nSTART 1\nRULE 1 RIGHT 99\n");
    EXPECT_THROW(machine.load(bad), std::out_of_range);
    std::stringstream unknown("BOGUS 1\n");
    EXPECT_THROW(machine.load(unknown), std::runtime_error);

    PostMachine loop;
    loop.addRule(Rule{1, Rule::Action::MoveRight, 1, 0});
    loop.setStartLabel(1);
    EXPECT_THROW(loop.run(3), std::runtime_error);
    EXPECT_EQ(loop.steps(), 3u);
}

TEST(PostMachineTest, MachineEqualityAndOutput) {
    PostMachine first;
    first.addRule(Rule{1, Rule::Action::Halt, 0, 0});
    PostMachine second = first;
    EXPECT_EQ(first, second);
    second.step();
    EXPECT_NE(first, second);
    std::stringstream output;
    output << first;
    EXPECT_NE(output.str().find("Step:"), std::string::npos);
}

/**
 * Unit Tests for the class
**/

#include <gtest/gtest.h>
#include "Werd.h"

class WerdTest : public ::testing::Test
{
	protected:
		WerdTest(){} //constructor runs before each test
		virtual ~WerdTest(){} //destructor cleans up after tests
		virtual void SetUp(){} //sets up before each test (after constructor)
		virtual void TearDown(){} //clean up after each test, (before destructor)
};
//there should be 5 guesses before failure if the secret is "Secret"
TEST(WerdTest, first_correct_guess) {
  Werd game("Secret"); //secret word is "Secret"
  ASSERT_EQ( true, game.guess("Secret") ); 
  //guess function input "Secret" and assert True
}

TEST(WerdTest, first_close_guess) {
  Werd game("Secret");
  ASSERT_EQ( false, game.guess("secret") );
}

TEST(WerdTest, count_many_close_guesses) {
  Werd game("Secret");
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
}


TEST(WerdTest, count_too_many_close_guesses_then_correct) {
  Werd game("Secret");
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( true, game.guess("Secret") ); //guess limit is reached but if given correct answer still should return true
}

TEST(WerdTest, count_guess_limit_reached) {
  Werd game("Secret");
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ(6, game.guesses()); //it seems guesses dont reset back to 0, so the count of guesses is massive
}

TEST(WerdTest, count_past_guess_limit_reached) {
  Werd game("Secret");
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") ); //7 guesses should still only return the limit of 6
  ASSERT_EQ(6, game.guesses());
}

TEST(WerdTest, count_fewer_guesses_than_limit) {
  Werd game("Secret");
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ(2, game.guesses());
}

TEST(WerdTest, count_some_wrong_guess_and_close_guess) {
  Werd game("Secret");
  ASSERT_EQ( false, game.guess("wrong") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ( false, game.guess("wrong") );
  ASSERT_EQ( false, game.guess("secret") );
  ASSERT_EQ(2, game.guesses());
}

TEST(WerdTest, max_distance) {
  Werd game("Secret");
  ASSERT_EQ(6, game.distance("verymuchthewrongguess")); //should return max distance of 6
}

TEST(WerdTest, empty_distance) {
  Werd game("Secret");
  ASSERT_EQ(6, game.distance("")); //should return max distance of 6
}

TEST(WerdTest, small_distance) {
  Werd game("Secret");
  ASSERT_EQ(2, game.distance("Secrab")); //should return max distance of 6
}

TEST(WerdTest, small_distance_symbols) {
  Werd game("Secret");
  ASSERT_EQ(2, game.distance("Secr#$")); //should return max distance of 6
}

TEST(WerdTest, smallest_distance) {
  Werd game("Secret");
  ASSERT_EQ(0, game.distance("Secret")); //should return max distance of 6
}
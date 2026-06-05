#ifndef MSSFMLVIEW_H
#define MSSFMLVIEW_H

#include <SFML/Graphics.hpp>
#include "board.h"

#define fieldHiddenTexture     grid[i][j]->setTextureRect(sf::IntRect({ 0 * frameWidth, 0}, {frameWidth, frameHeight}))
#define fieldRevealedTexture   grid[i][j]->setTextureRect(sf::IntRect({ 1 * frameWidth, 0}, {frameWidth, frameHeight}))
#define field1MineTexture      grid[i][j]->setTextureRect(sf::IntRect({ 2 * frameWidth, 0}, {frameWidth, frameHeight}))
#define field2MineTexture      grid[i][j]->setTextureRect(sf::IntRect({ 3 * frameWidth, 0}, {frameWidth, frameHeight}))
#define field3MineTexture      grid[i][j]->setTextureRect(sf::IntRect({ 4 * frameWidth, 0}, {frameWidth, frameHeight}))
#define field4MineTexture      grid[i][j]->setTextureRect(sf::IntRect({ 5 * frameWidth, 0}, {frameWidth, frameHeight}))
#define field5MineTexture      grid[i][j]->setTextureRect(sf::IntRect({ 6 * frameWidth, 0}, {frameWidth, frameHeight}))
#define field6MineTexture      grid[i][j]->setTextureRect(sf::IntRect({ 7 * frameWidth, 0}, {frameWidth, frameHeight}))
#define field7MineTexture      grid[i][j]->setTextureRect(sf::IntRect({ 8 * frameWidth, 0}, {frameWidth, frameHeight}))
#define field8MineTexture      grid[i][j]->setTextureRect(sf::IntRect({ 9 * frameWidth, 0}, {frameWidth, frameHeight}))
#define fieldFlaggedTexture    grid[i][j]->setTextureRect(sf::IntRect({10 * frameWidth, 0}, {frameWidth, frameHeight}))
#define fieldRevealMineTexture grid[i][j]->setTextureRect(sf::IntRect({11 * frameWidth, 0}, {frameWidth, frameHeight}))

class MSSFMLView
{
public:
    MSSFMLView(MinesweeperBoard& b);
    const void display(const bool& debug);
    const int frameWidth = 128;
    const int frameHeight = 128;
private:
    sf::IntRect fieldTextures[12];
    MinesweeperBoard& board;
};

#endif // MSSFMLVIEW_H
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <sstream>
#include <cstdlib>
using namespace sf;

void shiftBranches(Sprite b[], int n){
    for(int i=n-1;i>0;i--){
        b[i].setPosition(b[i-1].getPosition());
        b[i].setRotation(b[i-1].getRotation());
    }
    int r=rand()%3;
    if(r==0){ b[0].setPosition(590,-200); b[0].setRotation(180); }
    else if(r==1){ b[0].setPosition(1330,-200); b[0].setRotation(0); }
    else b[0].setPosition(3000,-200);
}

int main(){
RenderWindow window(VideoMode(800,600),"Timber Man");
View view(FloatRect(0,0,1980,1020));
window.setView(view);
window.setFramerateLimit(60);

Texture bgT,treeT,playerT,axeT,branchT,logT,ripT;
bgT.loadFromFile("graphics/background.png");
treeT.loadFromFile("graphics/tree.png");
playerT.loadFromFile("graphics/player.png");
axeT.loadFromFile("graphics/axe.png");
branchT.loadFromFile("graphics/branch.png");
logT.loadFromFile("graphics/log.png");
ripT.loadFromFile("graphics/rip.png");

Sprite bg(bgT),tree(treeT),player(playerT),axe(axeT),logg(logT),rip(ripT);
bg.setPosition(0,0); tree.setPosition(810,0);
player.setPosition(1130,708);
axe.setPosition(2300,800);
logg.setPosition(810,780);
rip.setPosition(2300,750);

const int N=6;
Sprite branch[N];
for(int i=0;i<N;i++){
 branch[i].setTexture(branchT);
 branch[i].setOrigin(220,40);
 branch[i].setPosition(3000,-200 + i*180);
}

Font font; font.loadFromFile("fonts/KOMIKAP_.ttf");
Text scoreT("SCORE = 0",font,90); scoreT.setPosition(20,20); scoreT.setFillColor(Color::Yellow);
Text msg("Press Enter",font,80); msg.setPosition(700,450);

RectangleShape bar(Vector2f(400,60));
bar.setFillColor(Color::Red);
bar.setPosition(760,920);

int score=0; float timeLeft=6; bool paused=true; bool logActive=false; int dir=1; bool dead=false;
Clock clock;

while(window.isOpen()){
 float dt=clock.restart().asSeconds();
 Event e;
 while(window.pollEvent(e)) if(e.type==Event::Closed) window.close();

 if(Keyboard::isKeyPressed(Keyboard::Enter)){
   paused=false; dead=false; score=0; timeLeft=6; msg.setString(""); rip.setPosition(2300,750); player.setPosition(1130,708);
 }

 if(!paused){
   if(Keyboard::isKeyPressed(Keyboard::Left)){
      score++; timeLeft +=0.25f; dir=-1;
      player.setPosition(790,708); player.setScale(-1,1);
      axe.setPosition(700,830);
      shiftBranches(branch,N);
      logActive=true;
   }
   else if(Keyboard::isKeyPressed(Keyboard::Right)){
      score++; timeLeft +=0.25f; dir=1;
      player.setPosition(1130,708); player.setScale(1,1);
      axe.setPosition(1070,830);
      shiftBranches(branch,N);
      logActive=true;
   } else axe.setPosition(2300,800);

   timeLeft -= dt;
   if(timeLeft<=0){ paused=true; msg.setString("TIMEOUT!!!"); }
 }

 if(logActive){
   logg.move(dir*900*dt,-500*dt);
   if(logg.getPosition().x< -300 || logg.getPosition().x>2300){ logActive=false; logg.setPosition(810,780);} 
 }

 for(int i=0;i<N;i++) branch[i].move(0,0);

 if(player.getGlobalBounds().intersects(branch[N-1].getGlobalBounds())){
   paused=true; dead=true; msg.setString("GAME OVER");
   rip.setPosition(player.getPosition().x,750);
   player.setPosition(2300,708);
 }

 std::stringstream ss; ss<<"SCORE = "<<score; scoreT.setString(ss.str());
 bar.setSize(Vector2f(timeLeft*66.6f,60));

 window.clear();
 window.draw(bg); window.draw(tree);
 for(int i=0;i<N;i++) window.draw(branch[i]);
 window.draw(player); window.draw(logg); window.draw(axe); window.draw(rip);
 window.draw(scoreT); window.draw(msg); window.draw(bar);
 window.display();
}
return 0;
}

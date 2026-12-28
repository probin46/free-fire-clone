package com.freefireclone;

import android.app.Activity;
import android.os.Bundle;
import android.graphics.*;
import android.view.*;
import java.util.*;

public class MainActivity extends Activity {
 @Override public void onCreate(Bundle b){super.onCreate(b);getWindow().getDecorView().setSystemUiVisibility(5894|1024|512|4096);setContentView(new GameView());}
 static class Unit {float x,y,hp=100,speed,angle;boolean player,alive=true;long shot;Unit(float x,float y,boolean p){this.x=x;this.y=y;player=p;speed=p?205:65+(float)Math.random()*40;}}
 static class Shot {float x,y,vx,vy;long born;boolean enemy;Shot(float x,float y,float vx,float vy,boolean e){this.x=x;this.y=y;this.vx=vx;this.vy=vy;enemy=e;born=System.currentTimeMillis();}}
 class GameView extends View {
  Paint p=new Paint(3);Random rng=new Random();ArrayList<Unit> bots=new ArrayList<>();ArrayList<Shot> shots=new ArrayList<>();Unit hero;
  boolean menu=true,ended=false,joy=false,fire=false;float mx,my;int kills=0,ammo=180,medkits=2;long last=0,start=0;float zone=850,world=1700;
  GameView(){super(MainActivity.this);setLayerType(View.LAYER_TYPE_SOFTWARE,null);}
  void startMatch(int count){bots.clear();shots.clear();hero=new Unit(850,850,true);kills=0;ammo=180;medkits=2;zone=850;for(int i=0;i<count;i++){double a=rng.nextDouble()*Math.PI*2;float r=280+rng.nextInt(480);bots.add(new Unit(850+(float)Math.cos(a)*r,850+(float)Math.sin(a)*r,false));}menu=false;ended=false;start=last=System.currentTimeMillis();}
  void color(int c){p.setColor(c);p.setStyle(Paint.Style.FILL);}
  void label(Canvas c,String s,float x,float y,int size,int col){color(col);p.setTextAlign(Paint.Align.LEFT);p.setTypeface(Typeface.create("sans-serif",Typeface.BOLD));p.setTextSize(size);c.drawText(s,x,y,p);}
  void button(Canvas c,float w,float y,String s){color(0xffbb8730);c.drawRoundRect(w*.24f,y,w*.76f,y+64,14,14,p);p.setTextAlign(Paint.Align.CENTER);p.setTextSize(18);p.setTypeface(Typeface.DEFAULT_BOLD);p.setColor(Color.WHITE);c.drawText(s,w/2,y+40,p);}
  @Override protected void onDraw(Canvas c){super.onDraw(c);float w=getWidth(),h=getHeight();if(menu){drawMenu(c,w,h);postInvalidateDelayed(100);return;}if(ended){drawGame(c,w,h);color(0xdd071018);c.drawRect(0,0,w,h,p);p.setTextAlign(Paint.Align.CENTER);p.setTextSize(42);p.setColor(Color.WHITE);c.drawText(hero.hp>0?"BOOYAH!":"ELIMINATED",w/2,h/2,p);p.setTextSize(18);c.drawText("Tap to return to lobby",w/2,h/2+48,p);return;}long now=System.currentTimeMillis();float dt=Math.min(.04f,(now-last)/1000f);last=now;update(dt,now);drawGame(c,w,h);postInvalidateDelayed(16);}
  void drawMenu(Canvas c,float w,float h){c.drawColor(0xff0b141b);p.setTextAlign(Paint.Align.CENTER);p.setTypeface(Typeface.create("sans-serif-black",1));p.setTextSize(43);p.setColor(0xffe6b54c);c.drawText("LAST ZONE",w/2,h*.23f,p);p.setTextSize(16);p.setColor(Color.WHITE);c.drawText("OFFLINE BATTLE ARENA",w/2,h*.30f,p);button(c,w,h*.42f,"QUICK FIGHT  •  1 BOT");button(c,w,h*.59f,"BATTLE ROYALE  •  50 BOTS");p.setTextSize(13);p.setColor(0xffaab4bc);c.drawText("MOVE  •  AIM  •  SURVIVE",w/2,h*.83f,p);}
  void update(float dt,long now){if(joy){hero.x=Math.max(45,Math.min(world-45,hero.x+mx*hero.speed*dt));hero.y=Math.max(45,Math.min(world-45,hero.y+my*hero.speed*dt));}
   zone=Math.max(180,850-(now-start)/1000f*4.8f);if(Math.hypot(hero.x-850,hero.y-850)>zone){hero.hp-=dt*8;}
   for(Unit b:bots){if(!b.alive)continue;float dx=hero.x-b.x,dy=hero.y-b.y,d=(float)Math.hypot(dx,dy);if(d>1){b.angle=(float)Math.atan2(dy,dx);float sp=d<170?-22:b.speed;b.x+=dx/d*sp*dt;b.y+=dy/d*sp*dt;}if(d<480&&now-b.shot>1300+rng.nextInt(900)){b.shot=now;float a=b.angle+(rng.nextFloat()-.5f)*.22f;shots.add(new Shot(b.x,b.y,(float)Math.cos(a)*460,(float)Math.sin(a)*460,true));}}
   if(fire&&ammo>0&&now-hero.shot>220){hero.shot=now;ammo--;Unit t=null;float best=650;for(Unit b:bots)if(b.alive){float d=(float)Math.hypot(b.x-hero.x,b.y-hero.y);if(d<best){best=d;t=b;}}if(t!=null){float a=(float)Math.atan2(t.y-hero.y,t.x-hero.x);shots.add(new Shot(hero.x,hero.y,(float)Math.cos(a)*920,(float)Math.sin(a)*920,false));}}
   Iterator<Shot> it=shots.iterator();while(it.hasNext()){Shot s=it.next();s.x+=s.vx*dt;s.y+=s.vy*dt;if(now-s.born>1300){it.remove();continue;}if(s.enemy){if(Math.hypot(s.x-hero.x,s.y-hero.y)<22){hero.hp-=9;it.remove();}}else{for(Unit b:bots)if(b.alive&&Math.hypot(s.x-b.x,s.y-b.y)<22){b.hp-=34;if(b.hp<=0){b.alive=false;kills++;}it.remove();break;}}}
   if(hero.hp<=0){hero.hp=0;ended=true;}int alive=0;for(Unit b:bots)if(b.alive)alive++;if(alive==0)ended=true;}
  void drawGame(Canvas c,float w,float h){c.drawColor(0xff354e3b);c.save();c.translate(w/2-hero.x,h/2-hero.y);color(0xff3e6045);c.drawRect(0,0,world,world,p);for(int x=0;x<world;x+=90)for(int y=0;y<world;y+=90){color(0xff557650);c.drawCircle(x+20,y+25,2,p);}for(int i=0;i<22;i++){float x=(i*197)%1550+60,y=(i*307)%1550+60;color(0xff655d4c);c.drawRoundRect(x,y,x+72,y+48,8,8,p);color(0xff887c62);c.drawRect(x+6,y+6,x+66,y+12,p);}
   p.setStyle(Paint.Style.STROKE);p.setStrokeWidth(5);p.setColor(0xffe95e50);c.drawCircle(850,850,zone,p);p.setStyle(Paint.Style.FILL);for(Shot s:shots){color(Color.YELLOW);c.drawCircle(s.x,s.y,5,p);}for(Unit b:bots)if(b.alive){color(0xffd34c42);c.drawCircle(b.x,b.y,18,p);color(0xff222222);c.drawRect(b.x-18,b.y-28,b.x+18,b.y-23,p);color(0xff55d56b);c.drawRect(b.x-18,b.y-28,b.x-18+36*b.hp/100,b.y-23,p);}color(0xff36b8ed);c.drawCircle(hero.x,hero.y,21,p);color(Color.WHITE);c.drawCircle(hero.x+7,hero.y-5,4,p);c.restore();
   int alive=1;for(Unit b:bots)if(b.alive)alive++;label(c,"HP "+(int)hero.hp+"     KILLS "+kills+"     ALIVE "+alive,22,34,18,Color.WHITE);label(c,"AMMO "+ammo, w-125,34,17,Color.WHITE);color(0x66555555);c.drawCircle(95,h-95,62,p);color(0x99ffffff);c.drawCircle(joy?w*.13f+mx*34:w*.13f,joy?h-95+my*34:h-95,24,p);color(fire?0xfff28b35:0xaae45a3b);c.drawCircle(w-100,h-98,56,p);p.setTextAlign(Paint.Align.CENTER);p.setTextSize(17);p.setColor(Color.WHITE);c.drawText("FIRE",w-100,h-92,p);}
  @Override public boolean onTouchEvent(MotionEvent e){float x=e.getX(),y=e.getY(),w=getWidth(),h=getHeight();int a=e.getActionMasked();if(menu){if(a==0){if(y>h*.4f&&y<h*.55f)startMatch(1);else if(y>h*.57f&&y<h*.75f)startMatch(50);}return true;}if(ended){if(a==0){menu=true;invalidate();}return true;}if(a==0||a==2||a==5){joy=false;fire=false;for(int i=0;i<e.getPointerCount();i++){float tx=e.getX(i),ty=e.getY(i);if(tx<w*.42f&&ty>h*.52f){joy=true;float dx=tx-w*.13f,dy=ty-(h-95),d=(float)Math.hypot(dx,dy);mx=d>10?Math.max(-1,Math.min(1,dx/65)):0;my=d>10?Math.max(-1,Math.min(1,dy/65)):0;}if(tx>w*.65f&&ty>h*.5f)fire=true;}return true;}if(a==1||a==3||a==6){if(e.getPointerCount()<=1){joy=false;fire=false;mx=my=0;}return true;}return true;}
 }
}

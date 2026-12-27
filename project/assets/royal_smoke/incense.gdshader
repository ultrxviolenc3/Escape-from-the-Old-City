shader_type canvas_item;
render_mode unshaded;
uniform float phase = 0.0;
void fragment(){
 float y=1.0-UV.y;
 float t=TIME*(1.65+phase*.08)+phase;
 float x=UV.x-.5;
 float s=0.0;
 for(int i=0;i<3;i++){
  float k=float(i);
  float a=10.0*y-t+k*.72;
  float d=x-y*(.19*sin(a)+.09*sin(1.7*a+.7*t)+.06*(k-1.0));
  float width=.022+.061*y;
  s+=exp(-d*d/(width*width))*(.19+.09*cos(14.0*y-2.0*t+k));
 }
 COLOR=vec4(1.0,.945,.82,s*(1.0-smoothstep(.15,1.0,y))*smoothstep(0.0,.06,y));
}

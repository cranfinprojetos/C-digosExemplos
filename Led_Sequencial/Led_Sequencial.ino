int pinled[8] = {11,10,9,8,7,6,5,4};
int x;
int numeroled;

void setup() 
{
  for (x=0; x<=7; x= x + 1) 
    {
        pinMode(pinled[x], OUTPUT);


    }
}

void loop() 
{  
for (numeroled = 0; numeroled<=7; numeroled = numeroled + 1)
    
    
    {
        
      digitalWrite(pinled[numeroled], HIGH);
     delay(400);

    }
    
    
    for (numeroled = 7; numeroled>=0; numeroled = numeroled - 1)
    
    
    {
        
      digitalWrite(pinled[numeroled], LOW);
       delay(400);
      }
    }
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv)
{  
   // parameter checking
   if (argc != 7) // $bin, y0[3], beta, gamma, # of steps 
   {
      puts("Recieved wrong number of parameters. Expected 6: S0, I0, R0, beta, gamma, and # of steps.");
      return 1;
   }

   // pass parameters from argv
   double_t Sn = atof(argv[1]);
   double_t In = atof(argv[2]);
   double_t Rn = atof(argv[3]);
   double_t beta = atof(argv[4]);
   double_t gamma = atof(argv[5]);
   size_t num_steps = (size_t)atoi(argv[6]);

   // TODO: clean up the above w/ argparse.h from libc

   // allocate appropriate space
   double_t* SIR_arr = malloc(3*sizeof(double_t)*num_steps);
   double_t* S = SIR_arr;
   double_t* I = SIR_arr + num_steps;
   double_t* R = SIR_arr + 2*num_steps;

   // precompute known variables
   double N = Sn + In + Rn;
   double ic = beta / N; // infectivity coefficient
   
   // compute loop: euler integration
   for (size_t n = 0; n < num_steps; ++n)
   {
      // write
      S[n] = Sn;
      I[n] = In;
      R[n] = Rn;
      
      // update
      Sn -= ic*In*Sn;
      In += ic*In*S[n] - gamma*Rn;
      Rn += gamma*Rn;
   }

   // TODO: confirm I did it right & don't have an off by 1

   // TODO: write the output so it can get thrown into gnuplot

   // TODO: rework the design to not be hardcoded
}

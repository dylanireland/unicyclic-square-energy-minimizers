// Floating point test of the formula for D = s+ - s- of a unicyclic graph (paper.tex, Lemma 2.3) and
// of the comparison with the cycle. Random unicyclic graphs with odd cycle length k = 3, ..., 11 and
// at most 15 vertices. D is computed from the eigenvalues (Jacobi) and, independently, from the
// matching numbers by quadrature of the integral. Also tested: the sign of D, and
// |D| <= 2(sec(pi/k) - 1) with equality only for the cycle itself.
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <random>
using namespace std;
int n; int A[40][40]; static double M[40][40];
double Dval(){
  for(int i=0;i<n;i++)for(int j=0;j<n;j++)M[i][j]=A[i][j];
  for(int sw=0;sw<80;sw++){
    double off=0;for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)off+=M[i][j]*M[i][j];
    if(off<1e-24)break;
    for(int p=0;p<n;p++)for(int q=p+1;q<n;q++){
      if(fabs(M[p][q])<1e-300)continue;
      double th=(M[q][q]-M[p][p])/(2*M[p][q]);
      double t=(th>=0?1:-1)/(fabs(th)+sqrt(th*th+1));
      double c=1/sqrt(t*t+1),s=t*c;
      for(int k=0;k<n;k++){double a=M[k][p],b=M[k][q];M[k][p]=c*a-s*b;M[k][q]=s*a+c*b;}
      for(int k=0;k<n;k++){double a=M[p][k],b=M[q][k];M[p][k]=c*a-s*b;M[q][k]=s*a+c*b;}
    }
  }
  double d=0;for(int i=0;i<n;i++)d+=M[i][i]*fabs(M[i][i]);
  return d;
}
// matching numbers of the graph induced on vertex set mask (n <= 24) by recursion on lowest vertex
vector<double> match(unsigned mask){
  int cnt=__builtin_popcount(mask);vector<double> r(cnt/2+1,0.0);
  if(mask==0){r[0]=1;return r;}
  int v=__builtin_ctz(mask);unsigned rest=mask&~(1u<<v);
  vector<double> a=match(rest);for(size_t j=0;j<a.size()&&j<r.size();j++)r[j]+=a[j];
  for(int u=0;u<n;u++)if((rest>>u&1)&&A[v][u]){vector<double> b=match(rest&~(1u<<u));for(size_t j=0;j<b.size();j++)if(j+1<r.size())r[j+1]+=b[j];}
  return r;
}
int main(int argc,char**argv){
  int trials=atoi(argv[1]);mt19937 rng(12345);
  int bad=0;double worst=0;
  for(int k=3;k<=11;k+=2){
    double bound=2*(1/cos(M_PI/k)-1);int eps=(k%4==1)?1:-1;
    for(int tr=0;tr<trials;tr++){
      n=k+(tr==0?0:1+rng()%(14-k+1)); if(n>15)n=15;
      for(int i=0;i<n;i++)for(int j=0;j<n;j++)A[i][j]=0;
      for(int i=0;i<k;i++){A[i][(i+1)%k]=A[(i+1)%k][i]=1;}
      for(int v=k;v<n;v++){int u=rng()%v;A[u][v]=A[v][u]=1;}
      double D=Dval();
      // integral
      unsigned all=(1u<<n)-1,cyc=(1u<<k)-1;
      vector<double> mg=match(all),mo=match(all&~cyc);
      auto f=[&](double t){double E=0,O=0;for(size_t j=0;j<mg.size();j++)E+=mg[j]*pow(t,n-2.0*j);
        for(size_t j=0;j<mo.size();j++)O+=mo[j]*pow(t,n-k-2.0*j);return t*atan2(2*O,E);};
      // substitution t = u/(1-u), u in (0,1), Simpson
      int N=20000;double I=0;
      for(int i=1;i<N;i++){double u=(double)i/N,t=u/(1-u);double w=(i%2?4:2);I+=w*f(t)/((1-u)*(1-u));}
      I+=(k==3?2.0:0.0); /* limit of the transformed integrand at u = 1 */ I*=1.0/(3*N);
      double Dint=-eps*4/M_PI*I;
      bool ok=(eps*D<0)&&(fabs(D)<=bound+1e-9)&&(fabs(D-Dint)<2e-5)&&(n==k?fabs(fabs(D)-bound)<1e-9:fabs(D)<bound-1e-9);
      if(!ok){bad++;printf("BAD k %d n %d D %.9f Dint %.9f bound %.9f\n",k,n,D,Dint,bound);}
      if(n>k&&fabs(D)/bound>worst)worst=fabs(D)/bound;
    }
  }
  printf("trials per k: %d, failures: %d, largest |D|/bound among non-cycles: %.6f\n",trials,bad,worst);
}

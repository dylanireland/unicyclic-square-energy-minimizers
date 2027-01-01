// Floating point test (Jacobi eigenvalues) of Theorem 1.1 in paper.tex: among unicyclic graphs of
// order n with cycle length k (odd, k < n), |D| = |s+ - s-| is largest exactly for H(n,k), the cycle
// C_k with the centre of a star K_{1,n-k-1} joined to one cycle vertex. Random graphs of three
// shapes are compared with H(n,k). Also prints |D(H(n,k))| for k = 3 and k = 5.
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <algorithm>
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
void clearA(){for(int i=0;i<n;i++)for(int j=0;j<n;j++)A[i][j]=0;}
void cyc(int k){for(int i=0;i<k;i++){A[i][(i+1)%k]=A[(i+1)%k][i]=1;}}
void makeH(int k){clearA();cyc(k);A[0][k]=A[k][0]=1;for(int v=k+1;v<n;v++){A[k][v]=A[v][k]=1;}}
bool isH(int k){ // degree test, enough here: vertex of degree n-k (or the pendant case) next to a cycle vertex of degree 3, rest leaves
  vector<int> d(n,0);for(int i=0;i<n;i++)for(int j=0;j<n;j++)d[i]+=A[i][j];
  int c3=0;for(int i=0;i<k;i++){if(d[i]>3)return false;if(d[i]==3)c3++;}
  if(c3!=1)return false;
  int big=0;for(int v=k;v<n;v++){if(d[v]==n-k)big++;else if(d[v]!=1)return false;}
  if(n==k+1)return true; if(n==k+2)return true; // path of length 2 attached is H(n,k) for n = k+2
  return big==1;
}
int main(int argc,char**argv){
  int trials=atoi(argv[1]);mt19937 rng(2027);long bad=0,tested=0;double closest=0;
  for(int k=3;k<=9;k+=2)for(n=k+1;n<=k+9&&n<=17;n++){
    makeH(k);double dh=fabs(Dval());
    if(k<=5)printf("k %d n %d |D(H)| = %.9f  bound for the cycle %.9f\n",k,n,dh,2*(1/cos(M_PI/k)-1));
    for(int tr=0;tr<trials;tr++){
      clearA();cyc(k);
      int style=rng()%3;
      for(int v=k;v<n;v++){int u=(style==0)?rng()%v:(style==1?(rng()%2?0:rng()%v):(v==k?0:(rng()%4?k:rng()%v)));A[u][v]=A[v][u]=1;}
      if(isH(k))continue;
      double d=fabs(Dval());tested++;
      if(d>=dh-1e-10){bad++;printf("BAD k %d n %d D %.12f DH %.12f\n",k,n,d,dh);}
      if(d/dh>closest)closest=d/dh;
    }
  }
  printf("graphs tested: %ld, failures: %ld, largest |D(G)|/|D(H)|: %.9f\n",tested,bad,closest);
}

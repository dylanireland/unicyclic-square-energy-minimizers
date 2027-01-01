// Floating point test (Jacobi eigenvalues) of Theorem 1.3 in paper.tex on random small graphs.
// Hypothesis H(r): G has an odd cycle, every odd cycle has length = r mod 4, and G - V(C) is a
// forest for every odd cycle C. Claim: D = s+ - s- > 0 if r = 3 and D < 0 if r = 1.
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <random>
using namespace std;
int n; int A[16][16]; static double M[16][16];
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
vector<unsigned> oddc; bool res[4];
void dfs(int s,int v,unsigned mask,int len){
  for(int u=s;u<n;u++)if(A[v][u]){
    if(u==s&&len>=3&&(len%2==1)){oddc.push_back(mask);res[len%4]=true;}
    else if(u>s&&!(mask>>u&1))dfs(s,u,mask|1u<<u,len+1);
  }
}
int par[16];int fnd(int x){return par[x]==x?x:par[x]=fnd(par[x]);}
bool forestOutside(unsigned mask){
  for(int i=0;i<n;i++)par[i]=i;
  for(int i=0;i<n;i++)if(!(mask>>i&1))for(int j=i+1;j<n;j++)if(!(mask>>j&1)&&A[i][j]){int a=fnd(i),b=fnd(j);if(a==b)return false;par[a]=b;}
  return true;
}
int main(int argc,char**argv){
  long trials=atol(argv[1]);mt19937 rng(777);
  long tested[4]={0,0,0,0},bad=0;double minabs=1e9;
  for(long tr=0;tr<trials;tr++){
    n=4+rng()%8;
    for(int i=0;i<n;i++)for(int j=0;j<n;j++)A[i][j]=0;
    for(int v=1;v<n;v++){int u=rng()%v;A[u][v]=A[v][u]=1;}
    int extra=1+rng()%4;
    for(int e=0;e<extra;e++){int a=rng()%n,b=rng()%n;if(a!=b)A[a][b]=A[b][a]=1;}
    oddc.clear();res[1]=res[3]=false;
    for(int s=0;s<n;s++)dfs(s,s,1u<<s,1);
    if(oddc.empty()||(res[1]&&res[3]))continue;
    bool ok=true;for(unsigned m:oddc)if(!forestOutside(m)){ok=false;break;}
    if(!ok)continue;
    int r=res[1]?1:3;double D=Dval();tested[r]++;
    if(fabs(D)<minabs)minabs=fabs(D);
    if((r==3&&!(D>1e-9))||(r==1&&!(D<-1e-9))){bad++;printf("BAD r %d n %d D %.9f\n",r,n,D);}
  }
  printf("graphs tested with r=1: %ld, with r=3: %ld, failures: %ld, smallest |D|: %.6f\n",tested[1],tested[3],bad,minabs);
}

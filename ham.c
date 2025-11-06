#include<stdio.h>

int find_redundant_bit(int m){
	int r=1;
	while(1<<r < m+r+1){
		r++;
	}
	return r;
}



void main(){
	int data[] = {1,0,1,0};
	int m = sizeof(data)/sizeof(int);
	int r = find_redundant_bit(m);
	int n = m+r;
	int box[n+1];
	int temp = 0,i,j=m;

	for(i=1;i<=n;i++){
		if((i&(i-1)) == 0){
			box[i] = 0;
		}
		else{
			box[i] = data[--j];
		}
	}

	for(i=0;i<r;i++){
		int pos = (1<<i);
		int parity = 0;
		for(j=1;j<=n;j++){
			if(j&pos)parity^=box[j];
		}
		box[pos] = parity;
		printf("%d ",box[pos]);
	}
	printf("\n");
	
	
	// changed finding logic 
	
	int changed[10],k=0;
	
	box[7] = 0; // changed bit

	for(i=0;i<r;i++){
		int pos = (1<<i);
		int parity = 0;
		for(j=1;j<=n;j++){
			if(j&pos)parity^=box[j];
		}
		changed[k++] = parity;
	}

	for(i=0;i<k;i++){
		printf("%d ",changed[i]);
	}
}


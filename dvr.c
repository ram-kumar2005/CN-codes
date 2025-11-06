// logic
//
for(i=0;i<max;i++){
	for(j=0;j<max;j++){
		for(k=0;k<max;k++){
			if(i!=j && i!=k && j!=k){
				if(cost[i][j]>cost[i][k]+cost[k][j]){
					cost[i][j] = cost[i][k]+cost[k][j];
				}
			}
		}
	}
}

#include<stdio.h>
#include<string.h>

//spc
void spc(){
        int type;  // if 1 then odd parity, if 0 then even parity
        char data[50];

        printf("Enter Data : ");
        scanf("%s",data);
        printf("Enter Type : ");
        scanf("%d",&type);

        int i,count=0;

        for(i=0;data[i]!='\0';i++){
                if(data[i]=='1')count++;
        }

        char addbit;
        if(type==1)
                addbit = (count%2)?'0':'1';
        else
                addbit = (count%2)?'1':'0';

        data[i] = addbit;
        data[i+1] = '\0';

        printf("Data : %s\n",data);
}

//2dpc


int addbit(int x){
        return (x%2)?1:0;
}


void _2dpc(){
        int row = 4,col = 8;
        int data[row+1][col+1];
        int i,j;
        int count;

        printf("Enter Data :-\n");
        for(i=0;i<row;i++){
                printf("Enter Data for Row %d: ",i+1);
                for(j=0;j<col;j++){
                        scanf("%d",&data[i][j]);
                }
        }

        for(i=0;i<row;i++){
                count = 0;
                for(j=0;j<col;j++){
                        if(data[i][j]==1)
                                count++;
                }
                data[i][j] = addbit(count);
        }

        for(j=0;j<col+1;j++){
                count = 0;
                for(i=0;i<row;i++){
                        if(data[i][j]==1)
                                count++;
                }
                data[i][j] = addbit(count);
        }

        for(i=0;i<row+1;i++){
                for(j=0;j<col+1;j++){
                        printf("%d ",data[i][j]);
                }
                printf("\n");
        }
}


//checksum
int add(int a){
        if (a==0)return 0;
        else if(a==1)return 1;
        else if(a==2)return 0;
        else return 1;
}

int carry(int a){
        if(a==0)return 0;
        else if(a==1)return 0;
        else if(a==2)return 1;
        else return 1;
}

void checksum(){
        int k = 4, m = 8;
        int data[k][m];

        int sum[m];
        int i,j;

        for(i=0;i<m;i++){
                sum[i] = 0;
        }

        for(i=0;i<k;i++){
                printf("Enter Data k : %d : ",i+1);
                for(j=0;j<m;j++){
                        scanf("%d",&data[i][j]);
                }
        }

        for(i=0;i<k;i++){
                for(j=0;j<m;j++){
                        printf("%d",data[i][j]);
                }
                printf("\n");
        }

        for(i=0;i<4;i++){
                j=m-1;
                int c = 0;
                for(j=m-1;j>=0;j--){
                        int temp = sum[j];
                        sum[j] = add(c + temp + data[i][j]);
                        c = carry(c + temp + data[i][j]);
                }
                if(c){
                        int k = m-1;
                        while(c && k>=0){

                                int temp = sum[k];
                                sum[k] = add(c + temp);
                                c = carry(c + temp);

                                k--;
                                if(k==-1 && c){
                                        k = m-1;
                                }
                        }
                }
        }

        for(i=0;i<m;i++){
                printf("%d",sum[i]);
        }
        printf("\n");

}
//crc

void crc(){
    int data[] = {1,0,0,1,0,0,1,0};
    int divisor[] = {1,0,0,1,1};
    int n1 = sizeof(data)/sizeof(int);
    int n2 = sizeof(divisor)/sizeof(int);
    int n3 = n1 + n2 - 1;
    int divident[n3];
    int i, j;

    //append zeros
    for (i = 0; i < n3; i++){
        if (i < n1)
            divident[i] = data[i];
        else
            divident[i] = 0;
    }

    for (i = 0; i < n1; i++){
        if (divident[i] == 1){
            for (j = 0; j < n2; j++)
                divident[i+j] ^= divisor[j];
        }
    }

    printf("Remainder : ");
    for (i = n1; i < n3; i++)
        printf("%d", divident[i]);
    printf("\n");
}

void main(){
        //spc();
        //_2dpc();
        //checksum();
        crc();
}

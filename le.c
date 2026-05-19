#include <stdio.h>
#include <stdlib.h>

int main()
{
    int bucket_size, leak_rate, num_pack;
    
    int bucket = 0;

    printf("\nenter the bucket capacity: ");
    scanf("%d",&bucket_size);

    printf("\nenter the leak rate: ");
    scanf("%d",&leak_rate);

    printf("\nenter the number of packets: ");
    scanf("%d",&num_pack);
    int packets[num_pack];
    printf("\nenter the size of each packets:\n");
    for(int i=0; i < num_pack; i++)
    {
        scanf("%d",&packets[i]);
    }

    printf("\nsimulating leaky bucket\n");
    printf("Time\t\tIncoming\t\tbucket\t\tleaked\t\tremaining\n");

    for(int i=0; i < num_pack; i++)
    {
        printf("%d\t\t%d\t",i+1,packets[i]);

        bucket = bucket + packets[i];

        if(bucket > bucket_size)
        {
            printf("\t\t%d(dropped, %d)\t\t",bucket_size, bucket - bucket_size);
            bucket = bucket_size;
        }
        else
        {
            printf("\t\t%d\t\t",bucket);
        }

        int leaked;
        if(bucket>=leak_rate)
        {
            leaked = leak_rate;
        }
        else
        {
            leaked = bucket;
        }
        bucket = bucket - leaked;
        printf("%d\t\t%d\n",leaked, bucket);
    }
    int time = num_pack + 1;
    while(bucket > 0)
    {
        int leaked;
        if(bucket>leak_rate)
        {
            leaked=leak_rate;
        }
        else
        {
            leaked=bucket;
        }
        printf("%d\t\t0\t\t\t%d\t\t%d\t%d\n", time, bucket, leaked, bucket - leaked);
        bucket = bucket - leaked;
        time++;
    }
    return 0;
}
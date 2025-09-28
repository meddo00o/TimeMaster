import pandas as pd
import matplotlib.pyplot as plt
import os
import numpy as np
import shutil
def clear():
    input("press enter to continue....")
    os.system("cls")
datetodate_path=r'C:\Users\ONLINE\Desktop\programming\c++\cs50 iti\final project\date to date'
dates_path = r'C:\Users\ONLINE\Desktop\programming\c++\cs50 iti\final project\dates'
os.makedirs(datetodate_path,exist_ok=True)
os.makedirs(dates_path,exist_ok=True)
while True:
    user_input=input('''Visualization:
1 - Show progress of current day
2 - Show progress of N last days
Enter:''')
    clear()
    file = pd.read_csv("daily_report.csv", header=None)
    file.columns = ["Date", "Total", "Completed", "Remaining", "Ratio"]
    if user_input=="1":
        last_days = file.iloc[-1]  
        plt.pie(
            [last_days["Completed"], last_days["Remaining"]],
            labels=["Completed", "Remaining"],
            autopct='%1.1f%%'
        )
        plt.title(f"Progress on {last_days['Date']}")
        plt.savefig(f"progress of {last_days['Date']}.png")
        plt.show()
        plt.close()
    
    
        dest_file = os.path.join(dates_path, f"progress of {last_days['Date']}.png")
        if not os.path.exists(dest_file):
            shutil.move(f"progress of {last_days['Date']}.png", dates_path)
        else:
            os.remove(f"progress of {last_days['Date']}.png")
            print("File already exists in destination folder!")
            clear()

    elif user_input=="2":
        try:   
            print("Number of days = ",len(file["Date"]))
            days=int(input("Enter number of days:"))
            last_days=file.tail(days)
            clear()
        except (ValueError,TypeError) :
            print('please enter numbers only!!!')
            clear()
            continue
        if not days<=len(file) :
            print("days in file is less than your input!!!!")
            clear()
            continue
        else:
            
            total_list=[]
            completed_list=[]
            total_list = last_days["Total"].tolist()
            completed_list = last_days["Completed"].tolist()

            x = np.arange(len(last_days["Date"]))  
            width = 0.20
            first_day=last_days["Date"].iloc[0]
            last_day=last_days["Date"].iloc[-1]
            if len(last_days)<11:
                plt.bar(x=x - width/2, height=completed_list, width=width, label='Completed', color="#FFCD02")
                plt.bar(x=x + width/2, height=total_list, width=width, label='Total', color="green")
                plt.title("if program show date all time")
                plt.xticks(x, last_days["Date"]) 
                plt.legend()
                plt.savefig(f"progress of {first_day} - {last_day}.png")
                plt.show()
                plt.close()
            else:
                plt.plot(x,completed_list,color="#FFCD02",label="Completed")
                plt.plot(x,total_list,color="green",label="Total",marker="o")
                plt.xticks([]) 
                plt.xlabel("Dates")
                plt.ylabel("Completed Tasks")
                plt.title(f"{first_day} : {last_day}")
                plt.legend()
                plt.savefig(f"progress of {first_day} - {last_day}.png")
                plt.show()
                plt.close()
            dest_file = os.path.join(datetodate_path, f"progress of {first_day} - {last_day}.png")
            if not os.path.exists(dest_file):
                shutil.move(f"progress of {first_day} - {last_day}.png", datetodate_path)
            else:
                os.remove(f"progress of {first_day} - {last_day}.png")
                print("File already exists in destination folder!")
                clear()
            
    else:
        print("please enter 1,2 only!!!!!")
        clear()
                
    









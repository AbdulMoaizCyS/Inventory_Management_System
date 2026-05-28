#include "CentralSystem.h"
#include "Product.h"
#include <iostream>
#include <vector>
#include <fstream>
#include <string>

Product* CheckIfProductExists(CentralSystem &M);
bool CheckDuplicateId(std::string newid,CentralSystem &M);




int main(){
    CentralSystem Manager;

    std::string choice;

    do{
        std::cout << "====WELCOME TO VADERS INVENTORY MANAGEMENT SYSTEM!====\n";
        std::cout << "====>PRESS 1 TO GO TO THE PRODUCT MENU!<====\n";
        std::cout << "====>PRESS 2 TO GO TO THE INVENTORY CONTROL MENU!<====\n";
        std::cout << "====>PRESS -1 TO EXIT VADERS IMS!<====\n";
        std::cin >> choice;

        if(choice == "1"){
            Product* Found;
            std::string subChoice1;
            do{
                std::cout << "|====>PRODUCT MENU!<====|\n";
                std::cout << "|====>PRESS 1 TO CHANGE PRODUCTS NAME!<====|\n";
                std::cout << "|====>PRESS 2 TO CHANGE PRODUCTS ID!<====|\n";
                std::cout << "|====>PRESS 3 TO CHANGE PRODUCTS CATEGORY!<====|\n";
                std::cout << "|====>PRESS 4 TO CHANGE PRODUCTS RE-STOCK LEVEL!<====|\n";
                std::cout << "|====>PRESS 5 TO CHANGE PRODUCTS PRICE!<====|\n";
                std::cout << "|====>PRESS 6 TO ADD MORE STOCK OF PRODUCT!<====|\n";
                std::cout << "|====>PRESS 7 TO REMOVE STOCK OF PRODUCT!<====|\n";
                std::cout << "|====>PRESS -1 TO EXIT PRODUCT MENU AND GO TO MAIN MENU!<====\n";
                std::cin >> subChoice1;

                if(subChoice1 == "1"){
                    Found = CheckIfProductExists(Manager);
                    if(Found==nullptr){
                        continue;
                    }else{
                        std::string temp;
                        std::cout << "|====>PLEASE ENTER THE NEW PRODUCT NAME!<====|\n";
                        std::cin >> std::ws;
                        std::getline(std::cin, temp);
                        (*Found).ChangeProductName(temp);
                        std::cout << "|====>PRODUCT NAME CHANGED!!<====|\n";
                        //std::cin >> std::ws;
                    }
                }else if(subChoice1 == "2"){
                    Found = CheckIfProductExists(Manager);
                    if(Found==nullptr){
                        continue;
                    }else{
                        bool flag;
                        std::string temp;
                        std::cout << "|====>PLEASE ENTER THE NEW PRODUCT ID!<====|\n";
                        std::cin >> std::ws;
                        std::cin >> temp;
                        flag = CheckDuplicateId(temp,Manager);
                        if(flag == true){
                            std::cout << "|====>ERROR! A PRODUCT WITH THIS ID ALREADY EXISTS!<====|\n";
                        }else{
                            (*Found).ChangeProductId(temp);
                            std::cout << "|===>PRPODUCT ID CHANGED!!!<====|\n";
                        }

                    }
                }else if(subChoice1 == "3"){
                    Found = CheckIfProductExists(Manager);
                    if(Found==nullptr){
                        continue;
                    }else{
                        std::string temp;
                        std::cout << "|====>PLEASE ENTER NEW PRODUCT CATEGORY!<====|\n";
                        std::cin >> std::ws;
                        std::getline(std::cin, temp);
                        (*Found).ChangeProductCategory(temp);
                        std::cout << "|====>PRODUCT CATEGORY CHANGED SUCCESFULY!<====|\n";
                        //std::cin >> std::ws;
                    }
                }else if(subChoice1 == "4"){
                    Found = CheckIfProductExists(Manager);
                    if(Found==nullptr){
                        continue;
                    }else{
                        int temp;
                        bool tFlag;int OldR;
                        OldR = (*Found).GetReorderLevel();
                        std::cout << "|====>OLD PRODUCT RESTOCK LEVEL IS: " << OldR << "<====|\n";
                        std::cout << "|====>PLEASE ENTER THE NEW RE-STOCK LEVEL!<====|\n";
                        std::cin >> temp;

                        tFlag =(*Found).SetReorderLevel(temp);
                        if(tFlag == false){
                            std::cout << "|====>ERROR! INVALID OPERATION!<====|\n";
                        }else{
                            std::cout << "|====>PRODUCT RE-STOCK LEVEL CHANGED!<====|\n";
                        }
                    }
                }else if(subChoice1 == "5"){
                    Found = CheckIfProductExists(Manager);
                    if(Found==nullptr){
                        continue;
                    }else{
                        double oldPrice;
                        double temp;
                        bool tFlag;
                        oldPrice = (*Found).GetPrice();
                        std::cout << "|====>OLD PRICE IS: " << oldPrice << "<====|\n";
                        std::cout << "|====>PLEASE ENTER THEW NEW PRICE OF PRODUCT!<====|\n";
                        std::cin >> temp;
                        tFlag = (*Found).SetProductPrice(temp);
                        if(tFlag == false){
                            std::cout << "|====>ERROR! INVALID OPERATION!<====|\n";
                        }else{
                            std::cout << "|====>PRODUCT PRICE CHANGED!<====|\n";
                        }
                    }
                }else if(subChoice1 == "6"){
                    Found = CheckIfProductExists(Manager);
                    if(Found==nullptr){
                        continue;
                    }else{
                        int NewStock=0;
                        bool flag=0;
                        std::cout << "|====>PLEASE ENTER HOW MUCH MORE STOCK YOU WANT TO ADD!<====|\n";
                        std::cin >> NewStock;
                        flag = (*Found).AddToStock(NewStock);
                        if(flag == false){
                            std::cout << "|====>INVALID OPERATION!<====|\n";
                        }else{
                            std::cout << "|====>MORE STOCK ADDED!<====|\n";
                        }
                    }
                        
                }else if(subChoice1 == "7"){
                    Found = CheckIfProductExists(Manager);
                    if(Found==nullptr){
                        continue;
                    }else{
                        bool flag=0;
                        int RemStock=0;
                        std::cout << "|====>PLEASE ENTER HOW MUCH STOCK YOU WANT TO REMOVE!<====|\n";
                        std::cin >> RemStock;
                        flag = (*Found).RemoveFromStock(RemStock);
                        if(flag == false){
                            std::cout << "|====>INVALID OPEATION!<====|\n";
                        }else{
                            std::cout << "|====>STOCK REMOVED!<====|\n";
                        }
                    } 
                        
                }else if(subChoice1 == "-1"){
                    std::cout << "|====>EXITING PRODUCT MENU!<====|\n";
                }else{
                    std::cout << "|====>INVALID INPUT!!!<====|\n";
                }


            }while(subChoice1!="-1");
            
        }else if(choice == "2"){
            std::string subChoice2;
            do{
            std::cout << "|====>INVENTORY CONTROL MENU!:<====|\n";
            std::cout << "|====>PRESS 1 TO ADD A NEW PRODUCT INTO THE INVENTORY!<====|\n";
            std::cout << "|====>PRESS 2 TO REMOVE A PRODUCT FROM THE INVENTORY!<====|\n";
            std::cout << "|====>PRESS 3 TO FIND A SPECIFIC PRODUCT FROM THE INVENTORY!<====|\n";
            std::cout << "|====>PRESS 4 TO DISPLAY ALL PRODUCTS CURRENTLY IN THE INVENTORY!<====|\n";
            std::cout << "|====>PRESS 5 TO SAVE ALL THE DATA IN A FILE!<====|\n";
            std::cout << "|====>PRESS 6 TO DETECT LOW-STOCK!<====|\n";
            std::cout << "|====>PRESS 7 TO CALCULATE TOTAL INVENTORY VALUE!<====|\n";
            std::cout << "|====>PRESS -1 TO EXIT THE INVENTORY MENU!<====|\n";
            std::cin >> subChoice2;

                if(subChoice2 == "1"){
                    std::string name,id,category;
                    int Stock,ReStock;
                    double Price;
                    bool flag = false;

                    std::cout << "|====>PLEASE ENTER NAME OF NEW PRODUCT!<====|\n";
                    std::cin >>std::ws;
                    std::getline(std::cin, name);

                    do{
                    std::cout << "|====>PLEASE ENTER ID OF NEW PRODUCT!<====|\n";
                    std::cin >> id;
                    if(Manager.SearchSpecificProduct(id)==nullptr){
                        flag = true;
                    }else{
                        std::cout << "|====>A PRODUCT WITH THIS ID ALREADY EXISTS!<====|\n";
                        std::cout << "|====>TRY AGAIN!<====|\n";
                    }
                    }while(flag == false);
                    std::cout << "|====>PLEASE ENTER CATEGORY OF NEW PRODUCT!<====|\n";
                    std::cin >> std::ws;
                    std::getline(std::cin, category);
                    std::cout << "|====>PLEASE ENTER PRICE OF NEW PRODUCT!<====|\n";
                    std::cin >> Price;
                    std::cout << "|====>PLEASE ENTER HOW MUCH STOCK WE WILL STORE INITIALLY!<====|\n";
                    std::cin >> Stock;
                    std::cout << "|====>AT WHAT LEVEL WOULD YOU EXPECT TO RE-STOCK!<====|\n";
                    std::cin >> ReStock;


                    Product New(name,id,category,Stock,ReStock,Price);
                    Manager.AddToinventory(New);
                    std::cout << "PRODUCT " << New.GetProductName() << " ADDED TO INVENTORY!\n";


                }else if(subChoice2 == "2"){
                    std::string temp;
                    bool flag=false;
                    std::cout << "|====>PLEASE ENTER THE PRODUCT ID WHICH YOU WANT REMOVED!<====|\n";
                    std::cin >> temp;
                    flag = Manager.DeleteProduct(temp);
                    if(flag == false){
                        std::cout << "|====>THE PRODUCCT ID YOU PROVIDED WAS INVALID!<====|\n";
                    }else{
                        std::cout << "PRODUCT WITH ID: " << temp << " REMOVED!<====|\n";
                    }
                }else if(subChoice2 == "3"){
                    std::string temp;
                    Product* Searched;
                    std::cout << "|====>PLEASE ENTER THE ID OF THE PRODUCT YOU WANT FOUND!<====|\n";
                    std::cin >> temp;
                    Searched = Manager.SearchSpecificProduct(temp);
                    if(Searched == nullptr){
                        std::cout << "|====>ITEM NOT FOUND IN INVENTORY!<====|\n";
                    }else{
                        std::cout << (*Searched).GetProductName() << " FOUND IN INVENTORY!\n";
                    }
                }else if(subChoice2 == "4"){
                    Manager.DisplayAllProduct();
                }else if(subChoice2 == "5"){
                    std::string path;
                    std::cout << "|====>PLEASE ENTER A VALID PATH TO SAVE FILE!<====|\n";
                    std::cin >> path;
                    Manager.SaveToFile(path);
                }else if(subChoice2 == "6"){
                    std::string temp;
                    bool flag=false;
                    std::cout << "|====>PLEASE ENTER PRODUCT ID OF WHICH YOU WANT TO CHECK LOW STOCK FOR!<====|\n";
                    std::cin >> temp;
                    flag = Manager.DetectLowStock(temp);

                    if(flag == false){
                        std::cout << "|====>PRODUCT WITH ID: " << temp << "; NO LOW STOCK DETECTED!<====|\n";
                    }else{
                        std::cout << "|====>PRODUCT WITH ID: " << temp << "; LOW STOCK DETECTED!<====|\n";
                    }

                }else if(subChoice2 == "7"){
                    double Total=0.00;
                    Total = Manager.TotalInventoryValue();
                    std::cout << "|====>" << Total << "<====|\n";
                    std::cout << "|====>RUPEES OF STOCK IN INVENTORY!<====|\n";
                }else if(subChoice2 == "-1"){
                    std::cout << "|====>EXITING THE INVENTORY MENU!<====\n";
                }else{
                    std::cout << "|====>INVALID INPUT!<====|\n";
                }
        }while(subChoice2 != "-1");



        }else if(choice == "-1"){
            std::cout << "====>EXITING VADERS IMS!<====\n";
        }else{
            std::cout << "====>INVALID INPUT!!<====\n";
        }

    }while(choice!="-1");

}

Product* CheckIfProductExists(CentralSystem &M){

    std::string id;
    Product* SearchedUp;

    std::cout << "|====>PLEASE ENTER THE PRODUCT ID!<====|\n";
    std::cin >> id; 

    SearchedUp = (M).SearchSpecificProduct(id);
    if(SearchedUp == nullptr){
        std::cout << "INVALID PRODUCT ID!\n";
        return nullptr;
    }else{
        return SearchedUp;
    }

}
bool CheckDuplicateId(std::string newid,CentralSystem &M){
    Product* NewCheck;
    NewCheck = M.SearchSpecificProduct(newid);
    if(NewCheck == nullptr){
        return false;
    }else{
        return true;
    }
}
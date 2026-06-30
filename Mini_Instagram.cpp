#include<iostream>
#include<string>
#include<ctime>
using namespace std;
class Notification
{
public:
	string Noti;
	Notification* next;
	Notification(string notif)
	{
		Noti = notif;
		next = NULL;
	}
};
class Noti_Queue
{
	Notification* front;
	Notification* rear;
public:
	Noti_Queue()
	{
		front = rear = NULL;
	}
	void enqueue_message(string noti)
	{
		Notification* newNoti = new Notification(noti);
		if (front == NULL)
			front = rear = newNoti;
		else
		{
			rear->next = newNoti;
			rear = newNoti;
		}
	}
	void dequeue_message()
	{
		if (front == NULL)
		{
			return;
		}
		if (front == rear)
		{
			delete front;
			front = NULL;
			rear = NULL;
		}
		else
		{
			Notification* temp = front;
			front = front->next;
			delete temp;
			temp = NULL;
		}
	}
	void Delete_all()
	{
		while (front != NULL)
		{
			dequeue_message();
		}
	}
	void print_notifications()
	{
		int i = 1;
		Notification* current = front;
		if (current == NULL)
		{
			cout << "No Notifications!\n";
			return;
		}
		while (current != NULL)
		{
			cout << i << ": " << current->Noti;
			i++;
			current = current->next;
		}
	}
};
class Message
{
public:
	string mes;
	Message* next;
	Message(string mes)
	{
		this->mes = mes;
		next = NULL;
	}
};
class MessageUser
{
public:
	string Name;
	Message* top;
	MessageUser* next;
	MessageUser(string name)
	{
		Name = name;
		top = NULL;
		next = NULL;
	}
};
class Messaging
{
public:
	MessageUser* Messageuser;
	Messaging()
	{
		Messageuser = NULL;
	}
	void createMessageUser(string receiver)
	{
		MessageUser* newuser = new MessageUser(receiver);
		if (Messageuser == NULL)
		{
			Messageuser = newuser;
		}
		else
		{
			newuser->next = Messageuser;
			Messageuser = newuser;
		}
	}
	MessageUser* findMessageUser(string temp)
	{
		MessageUser* current = Messageuser;
		while (current != NULL)
		{
			if (current->Name == temp)
				return current;
			current = current->next;
		}
		return nullptr;
	}
	void ReceiveMessage(string sender, string message)
	{
		MessageUser* current;
		if (Messageuser == NULL || findMessageUser(sender) == NULL)
		{
			createMessageUser(sender);
		}
		current = Messageuser;
		while (current != NULL)
		{
			if (current->Name == sender)
			{
				Message* newMess = new Message(message);
				if (current->top == NULL)
				{
					current->top = newMess;
				}
				else
				{
					newMess->next = current->top;
					current->top = newMess;
				}
				return;
			}
			current = current->next;
		}
	}
	void printMessages()
	{
		string user_find;
		int i = 1;
		MessageUser* current = Messageuser;
		if (current == NULL)
		{
			cout << "No Messages!\n";
			return;
		}
		while (current != NULL)
		{
			cout << i << ". " << current->Name << endl;
			i++;
			current = current->next;
		}
		cout << "Enter Name of user you want to see chat: ";
		getline(cin, user_find);
		current = findMessageUser(user_find);
		if (current == NULL)
		{
			cout << "Invalid Input!\n";
			return;
		}
		Message* current_message = current->top;
		i = 1;
		while (current_message != NULL)
		{
			cout << i << ". " << current_message->mes << endl;
			current_message = current_message->next;
			i++;
		}
	}
};
class Post
{
	string mypost;
	tm Localtime;
	string name;
public:
	Post* next;
	Post(string post, string name)
	{
		this->mypost = post;
		this->name = name;
		next = NULL;
		time_t currenttime = time(0);
		localtime_s(&Localtime, &currenttime);
	}
	tm getTime()
	{
		return Localtime;
	}
	string getpost()
	{
		return mypost;
	}
	string getname() 
	{
		return name;
	}
};
class posts_user
{
public:
	Post* top = NULL;
	posts_user(){}
	void addPost(string post, string name)
	{ 
		Post* post_temp = new Post(post, name);
		if (top == NULL)
		{
			top = post_temp;
		}
		else
		{
			post_temp->next = top;
			top = post_temp;
		}
	}
};
class FollowNode
{
public:
	string name;
	FollowNode* next;
	FollowNode(string name)
	{
		this->name = name;
		next = NULL;
	}
};

class FollowList
{
public:

	string name;// name of current user
	FollowList* next;

	FollowNode* front;
	FollowNode* rear; //for requests

	FollowNode* Followers;
	FollowList(string name)
	{
		this->name = name;
		//head = NULL;
		next = NULL;
		front = rear = NULL;
		Followers = NULL;
	}
};
class Follow
{
	FollowList* user;
public:
	Follow()
	{
		user = nullptr;
	}
	int Display_Pending_Requests(const string& receiver)
	{
		int i = 1;
		if (user == NULL || user->front == NULL)
		{
			cout << "No pending requests for " << receiver << ".\n";
			return 0;
		}
		FollowNode* current = user->front;
		cout << "Pending requests for " << receiver << ":\n";
		while (current)
		{
			cout << i << ". " << current->name << "\n";
			current = current->next;
			i++;
		}
		return 1;
	}
	bool CheckFollowers(string name)
	{
		if (user == NULL || user->Followers == NULL)
		{
			return 0;
		}
		FollowNode* temp = user->Followers;
		while (temp != NULL)
		{
			if (temp->name == name)
			{
				return 1;
			}
			temp = temp->next;
		}
		return 0;
	}
	void print_follower_list()
	{
		int i = 1;
		if (user == NULL || user->Followers == NULL)
		{
			cout << "No Followers!\n";
			return;
		}
		FollowNode* temp = user->Followers;
		cout << "Followers: \n";
		while (temp != NULL)
		{
			cout << i << ". " << temp->name << endl;
			i++;
			temp = temp->next;
		}
	}
	FollowList* findUser(const string& user_name)
	{
		FollowList* current = user;
		while (current != NULL)
		{
			if (current->name == user_name)
				return current;
			current = current->next;
		}
		return nullptr;
	}
	void addUser(const string& user)
	{
		if (findUser(user))
		{
			cout << "User already exists.\n";
			return;
		}
		FollowList* newUser = new FollowList(user);
		if (this->user == NULL)
			this->user = newUser;
		else
		{
			newUser->next = this->user;
			this->user = newUser;
		}
	}
	void Accept_Single_Request()
	{
		if (user == NULL || user->front == NULL)
		{
			return;
		}
		FollowNode* temp_node = new FollowNode(user->front->name);
		dequeue_request();
		if (user->Followers == NULL)
		{
			user->Followers = temp_node;
		}
		else
		{
			temp_node->next = user->Followers;
			user->Followers = temp_node;
		}
		dequeue_request();
	}
	void dequeue_request()
	{
		if (user->front == NULL)
		{
			return;
		}
		if (user->front == user->rear)
		{
			delete user->front;
			user->front = NULL;
			user->rear = NULL;
		}
		else
		{
			FollowNode* temp = user->front;
			user->front = user->front->next;
			delete temp;
			temp = NULL;
		}
	}
	void Accept_all_Request()
	{
		FollowNode* temp_front = user->front;
		while (temp_front != NULL)
		{
			FollowNode* temp = new FollowNode(temp_front->name);
			FollowNode* del_temp = temp_front;
			if (user->Followers == NULL)
			{
				user->Followers = temp;
			}
			else
			{
				temp->next = user->Followers;
				user->Followers = temp;
			}
			temp_front = temp_front->next;
			delete del_temp;
			del_temp = NULL;
		}
		user->front = NULL;
		user->rear = NULL;
	}
	void Delete_all_Request()
	{
		FollowNode* temp_front = user->front;
		while (temp_front != NULL)
		{
			FollowNode* del_temp = temp_front;
			temp_front = temp_front->next;
			delete del_temp;
			del_temp = NULL;
		}
		user->front = NULL;
		user->rear = NULL;
	}
	void Delete_Single_Request()
	{
		FollowNode* temp_node = user->front;
		user->front = user->front->next;
		delete temp_node;
		temp_node = NULL;
	}
	bool recieveReq(string sender, string reciever)
	{
		FollowNode* current;
		if (findUser(reciever) == NULL)
			addUser(reciever);
		current = user->front;
		while (current != NULL)
		{
			if (current->name == sender)
			{
				cout << "Already Sent!\n";
				return 0;
			}
			current = current->next;
		}
		current = user->Followers;
		while (current != NULL)
		{
			if (current->name == sender)
			{
				cout << "Already Following!\n";
				return 0;
			}
			current = current->next;
		}
		FollowNode* temp = new FollowNode(sender);
		if (user->front == NULL)
		{
			user->front = user->rear = temp;
		}
		else
		{
			user->rear->next = temp;
			user->rear = temp;
		}
		cout << "Follow request sent by " << sender << "!\n";
		return 1;
	}
};
class User
{
	string name;
	string password;
	string city;
public:
	static posts_user posts;
	Follow follow_request;
	Messaging MSG;
	Noti_Queue notifications;
	User(string name, string password, string city)
	{
		this->name = name;
		this->password = password;
		this->city = city;
	}
	string get_name() const
	{
		return name;
	}
	string get_password() const
	{
		return password;
	}
	string get_city() const
	{
		return city;
	}
};
posts_user User::posts;
class BSTNode
{
public:
	User* data;
	BSTNode* left;
	BSTNode* right;
	tm logout;
	BSTNode(string name, string password, string city)
	{
		data = new User(name, password, city);
		left = right = NULL;
	}
};
class BST
{
	BSTNode* root = NULL;
	void create_new_user(BSTNode*& tempNode, BSTNode*& temp, string name, string password, string city)
	{
		if (temp == NULL)
		{
			BSTNode* newtemp = new BSTNode(name, password, city);
			temp = newtemp;
			tempNode = temp;
		}
		else if (name < temp->data->get_name())
		{
			create_new_user(tempNode, temp->left, name, password, city);
		}
		else if (name > temp->data->get_name())
		{
			create_new_user(tempNode, temp->right, name, password, city);
		}
		else
		{
			cout << "Same Username, Try another one\n";
		}
	}
	void search_user(BSTNode*& temp_2, BSTNode*& temp, string name)
	{
		if (temp == NULL)
		{
			cout << "User Not Found!\n";
			return;
		}
		else if (name < temp->data->get_name())
		{
			search_user(temp_2, temp->left, name);
		}
		else if (name > temp->data->get_name())
		{
			search_user(temp_2, temp->right, name);
		}
		else
		{
			temp_2 = temp;
		}
	}
public:
	bool Signup()
	{
		BSTNode* tempNode = NULL;
		string name, password, city;
		cout << "Enter Username: ";
		getline(cin, name);
		if (name.length() == 0)
		{
			cout << "Wrong input!\n";
			return 0;
		}
		while (password.length() < 8)
		{
			cout << "Enter Password: ";
			getline(cin, password);
			if(password.length() < 8)
			cout << "Password should contain atleast 8 characters!\n";
		} 
		do 
		{
			cout << "Enter your City: ";
			getline(cin, city);
			if (city.length() == 0)
				cout << "City can't be empty!\n";
		} while (city.length() == 0);
		create_new_user(tempNode, root, name, password, city);
		if (tempNode == NULL)
			return 0;
		Menu(tempNode);
	}
	void login()
	{
		BSTNode* temp = NULL;
		string name, password;
		cout << "Enter User Name: ";
		getline(cin, name);
		search_user(temp, root, name);
		if (temp != NULL)
		{
			while (1)
			{
				cout << "Enter Password: ";
				getline(cin, password);
				if (password == temp->data->get_password())
				{
					cout << "WELCOME " << name << "!\n";
					break;
				}
				else
				{
					cout << "Wrong Password, Try Again!\n";
				}
			}
			Menu(temp);
		}
		else
			return;
	}
	void NewPost(BSTNode*& temp, string posting)
	{
		temp->data->posts.addPost(posting, temp->data->get_name());
	}
	void Search_User_follow(BSTNode*& temp, string req)
	{
		string send;
		BSTNode* temp_1 = NULL;
		search_user(temp_1, root, req);
		if (temp_1 == NULL)
		{
			return;
		}
		cout << "ID Found!\n";
		cout << "User-Name: " << temp_1->data->get_name() << "\nCity: " << temp_1->data->get_city() << endl;
		cout << "Last Online at: " << temp_1->logout.tm_hour << ":" << temp_1->logout.tm_min << " On " << temp_1->logout.tm_mday << "/" << (temp_1->logout.tm_mon + 1) << "/" << (temp_1->logout.tm_year + 1900) << endl;
		if (temp->data->get_name() == temp_1->data->get_name())
		{
			cout << "Can't send request to yourself!\n";
			return;
		}
		cout << "Want to send request? (1 OR 0): ";
		getline(cin, send);
		if (send.length() > 1)
		{
			cout << "Wrong Input!\n";
			return;
		}

		if (send[0] == '1')
		{
			if (temp_1->data->follow_request.recieveReq(temp->data->get_name(), temp_1->data->get_name()))
				temp_1->data->notifications.enqueue_message(temp->data->get_name() + " Has Sent you Follow Request!\n");
		}
		else if (send[0] == '0')
		{
			cout << "Returning!\n";
		}
		else
		{
			cout << "Wrong Input!\n";
		}
	}
	void Accept_All(BSTNode* current)
	{
		current->data->follow_request.Accept_all_Request();
	}
	void Delete_All(BSTNode* current)
	{
		current->data->follow_request.Delete_all_Request();
	}
	void Accept_Single(BSTNode* current)
	{
		current->data->follow_request.Accept_Single_Request();
	}
	void Delete_Single(BSTNode* current)
	{
		current->data->follow_request.Delete_Single_Request();
	}
	int Display_req(BSTNode* current)
	{
		if (current->data->follow_request.Display_Pending_Requests(current->data->get_name()))
			return 1;
		return 0;
	}
	void print_follow(BSTNode* current)
	{
		current->data->follow_request.print_follower_list();
	}
	void Message_user(BSTNode* current, string user)
	{
		BSTNode* temp_1 = NULL;
		search_user(temp_1, root, user);
		if (temp_1 == NULL)
		{
			return;
		}
		if (temp_1->data->get_name() == current->data->get_name())
		{
			cout << "Can't message to yourself!\n";
			return;
		}
		if (temp_1->data->follow_request.CheckFollowers(current->data->get_name()))
		{
			string msg;
			cout << "Enter Your Message: ";
			getline(cin, msg);
			temp_1->data->MSG.ReceiveMessage(current->data->get_name(), msg);
			temp_1->data->notifications.enqueue_message(current->data->get_name() + " Send you a message!\n");
		}
		else
		{
			cout << "You are not Following " << temp_1->data->get_name() << endl;
		}
	}
	void viewNotification(BSTNode* temp)
	{
		temp->data->notifications.print_notifications();
		temp->data->notifications.Delete_all();
	}
	void print_MSG(BSTNode* temp)
	{
		temp->data->MSG.printMessages();
	}
	void newsfeed(BSTNode* temp)
	{
		Post* temp_post = temp->data->posts.top;
		int i = 1;
		bool flag = 0;
		while (temp_post != NULL)
		{
			BSTNode* temp_2;
			string name = temp_post->getname();
			search_user(temp_2, root, name);
			if (temp_2->data->follow_request.CheckFollowers(temp->data->get_name()))
			{
				tm temptime = temp_post->getTime();
				cout << "Name: " << temp_2->data->get_name() << endl;
				cout <<  "Post # " << i << ":\n" << temptime.tm_hour << ":" << temptime.tm_min << ":" << temptime.tm_sec;
				cout << "\n" << temp_post->getpost() << endl;
				i++;
				flag = 1;
				cout << endl;
 			}
			temp_post = temp_post->next;
		}
		if (!flag)
		{
			cout << "No Posts!\n";
		}
	}
	void Menu(BSTNode*& current_user)
	{
		int ret;
		string choice_user;
		int choice_1 = 0;
		string choice_user_2;
		int choice_2 = 0;
		string post;
		string request;
		string mes_user;
		time_t currenttime;
		tm log;
		while (1)
		{
			system("cls");
			cout << "1. Message\n2. Post\n3. Display Posts\n4. Manage Follow Request\n5. View Followers\n6. Notifications\n7. Search User\n8. NewsFeed\n9: Logout\n";
			cout << "Enter Your Choice: ";
			getline(cin, choice_user);
			if(choice_user.length() > 1)
			{
				cout << "Wrong Input, Enter Again\n";
				system("pause");
				continue;
			}
			choice_1 = choice_user[0] - '0';
			switch (choice_1)
			{
			case 1:
				cout << "\n1. Send Message\n2. View Message\nEnter Your Choice: ";
				getline(cin, choice_user_2);
				if (choice_user_2.length() > 1)
				{
					cout << "Wrong Input\n";
					break;
				}
				choice_2 = choice_user_2[0] - '0';
				switch (choice_2)
				{
				case 1:
					cout << "Enter Name of User you want to send Message: ";
					getline(cin, mes_user);
					Message_user(current_user, mes_user);
					break;
				case 2:
					print_MSG(current_user);
					break;
				default:
					cout << "Wrong input!\n";
					break;
				}
				break;
			case 2:
				cout << "Enter Something you want to post: ";
				getline(cin, post);
				NewPost(current_user, post);
				break;
			case 3:
				print(current_user);
				break;
			case 4:
				if (Display_req(current_user))
				{
					cout << "\n1. Accept All\n2. Delete All\n3. Accept one from top\n4. Delete any one from top\nEnter Your Choice: ";
					getline(cin, choice_user_2);
					if (choice_user_2.length() > 1)
					{
						cout << "Wrong Input!\n";
						break;
					}
					choice_2 = choice_user_2[0] - '0';
					switch (choice_2)
					{
					case 1:
						Accept_All(current_user);
						break;
					case 2:
						Delete_All(current_user);
						break;
					case 3:
						Accept_Single(current_user);
						break;
					case 4:
						Delete_Single(current_user);
						break;
					default:
						cout << "Wrong Input!\n";
						break;
					}
				}
				break;
			case 5:
				print_follow(current_user);
				break;
			case 6:
				viewNotification(current_user);
				break;
			case 7:
				cout << "Enter Name of ID: ";
				getline(cin, request);
				Search_User_follow(current_user, request);
				break;
			case 8:
				newsfeed(current_user);
				break;
			case 9:
				cout << "Logout Successfully!\n";
				currenttime = time(0);
				localtime_s(&log, &currenttime);
				current_user->logout = log;
				return;
				break;
			default:
				cout << "Wrong input, Enter again!\n";
			}
			system("pause");
		}
	}
	void print(BSTNode* temp)
	{
		int i = 1;
		Post* post_temp = temp->data->posts.top;
		if (post_temp == NULL)
			cout << "No Posts!\n";
		while (post_temp != NULL)
		{
			if (post_temp->getname() == temp->data->get_name())
			{
				tm temptime = post_temp->getTime();
				cout << "Post # " << i << ":\n" << temptime.tm_hour << ":" << temptime.tm_min << ":" << temptime.tm_sec;
				cout << "\n" << post_temp->getpost() << endl;
				i++;
				cout << endl;
			}
			post_temp = post_temp->next;
		}
	}
};
int main()
{
	string choice;
	int choice_1;
	BST Instagram;
	while (1)
	{
		system("cls");
		cout << "1. Login\n2. Signup\n3. Exit\n";
		cout << "Enter Your Choice: ";
		getline(cin, choice);
		if (choice.length() > 1)
		{
			cout << "Wrong Input, Enter again!\n";
			system("pause");
			continue;
		}
		choice_1 = choice[0] - '0';
		switch (choice_1)
		{
		case 1:
			Instagram.login();
			break;
		case 2:
			Instagram.Signup();
			break;
		case 3:
			exit(0);
			break;
		default:
			cout << "Wrong Input, Enter again!\n";
		}
		system("pause");
	}
}
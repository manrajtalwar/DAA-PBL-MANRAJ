#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;
struct Room {string id,block;int seats;};
struct Group {string id,home;int size;};
struct Teacher {string id,name;int limit,assigned=0;};
struct Course {string id,title;int group,hours;vector<int> qualified;int teacher=-1;};
struct Lecture {int course,teacher,group,room,slot;};
vector<Room> rooms;vector<Group> groups;vector<Teacher> teachers;vector<Course> courses;vector<Lecture> plan;
int days=5,periods=6;string termName;
int findGroup(string s){for(int i=0;i<(int)groups.size();i++)if(groups[i].id==s)return i;return -1;}
int findTeacher(string s){for(int i=0;i<(int)teachers.size();i++)if(teachers[i].id==s)return i;return -1;}
int findCourse(string s){for(int i=0;i<(int)courses.size();i++)if(courses[i].id==s)return i;return -1;}
string trim(string s){size_t p=s.find_first_not_of(" \t");return p==string::npos?"":s.substr(p);}
bool load(string path){ifstream f(path);if(!f){cout<<"Cannot open file: "<<path<<"\n";return false;}rooms.clear();groups.clear();teachers.clear();courses.clear();plan.clear();string line;vector<pair<string,vector<string>>> ranks;int n=0;
while(getline(f,line)){n++;line=line.substr(0,line.find('#'));istringstream in(line);string tag;in>>tag;if(tag.empty())continue;
if(tag=="TERM"){getline(in,termName);termName=trim(termName);}else if(tag=="GRID")in>>days>>periods;
else if(tag=="ROOM"){Room r;in>>r.id>>r.seats>>r.block;rooms.push_back(r);}
else if(tag=="GROUP"){Group g;in>>g.id>>g.size>>g.home;groups.push_back(g);}
else if(tag=="TEACHER"){Teacher t;in>>t.id>>t.limit;getline(in,t.name);t.name=trim(t.name);teachers.push_back(t);}
else if(tag=="COURSE"){Course c;string g;in>>c.id>>g>>c.hours;getline(in,c.title);c.title=trim(c.title);c.group=findGroup(g);if(c.group<0){cout<<"Invalid group on line "<<n<<"\n";return false;}courses.push_back(c);}
else if(tag=="RANK"){string c,t;in>>c;vector<string> ts;while(in>>t)ts.push_back(t);ranks.push_back({c,ts});}
}
for(auto &r:ranks){int c=findCourse(r.first);if(c<0)continue;for(auto &id:r.second){int t=findTeacher(id);if(t>=0)courses[c].qualified.push_back(t);}}
if(days<1||periods<1||rooms.empty()||groups.empty()||teachers.empty()||courses.empty()){cout<<"Invalid or incomplete input data.\n";return false;}
cout<<"Loaded "<<termName<<": "<<groups.size()<<" groups, "<<teachers.size()<<" teachers, "<<courses.size()<<" courses, "<<rooms.size()<<" rooms.\n";return true;}
// GREEDY: choose the first qualified teacher with free course capacity.
void build(){plan.clear();for(auto &t:teachers)t.assigned=0;int unstaffed=0,unscheduled=0;
for(auto &c:courses){c.teacher=-1;for(int t:c.qualified)if(teachers[t].assigned<teachers[t].limit){c.teacher=t;teachers[t].assigned++;break;}if(c.teacher<0)unstaffed++;}
// GREEDY: for each lecture, choose the first conflict-free slot and smallest fitting free room.
for(int ci=0;ci<(int)courses.size();ci++){Course &c=courses[ci];if(c.teacher<0){unscheduled+=c.hours;continue;}for(int h=0;h<c.hours;h++){
bool placed=false;for(int slot=0;slot<days*periods&&!placed;slot++){bool busy=false;for(auto &l:plan)if(l.slot==slot&&(l.teacher==c.teacher||l.group==c.group)){busy=true;break;}if(busy)continue;
int best=-1;for(int r=0;r<(int)rooms.size();r++){if(rooms[r].seats<groups[c.group].size)continue;bool used=false;for(auto &l:plan)if(l.slot==slot&&l.room==r){used=true;break;}if(!used&&(best<0||rooms[r].seats<rooms[best].seats))best=r;}
if(best>=0){plan.push_back({ci,c.teacher,c.group,best,slot});placed=true;}}
if(!placed)unscheduled++;}}
cout<<"Built timetable: "<<plan.size()<<" lectures scheduled, "<<unstaffed<<" courses without teachers, "<<unscheduled<<" lectures unscheduled.\n";
if(unscheduled)cout<<"Note: Greedy does not guarantee every lecture can be scheduled.\n";}
string day(int s){static const char* names[]={"Mon","Tue","Wed","Thu","Fri","Sat","Sun"};return names[(s/periods)%7];}
void show(string code){vector<Lecture> result;for(auto l:plan)if(groups[l.group].id==code||teachers[l.teacher].id==code||rooms[l.room].id==code)result.push_back(l);sort(result.begin(),result.end(),[](Lecture a,Lecture b){return a.slot<b.slot;});if(result.empty()){cout<<"No scheduled lectures found for '"<<code<<"'. Try BCA1, CSE3A, T01 or LT1.\n";return;}
cout<<"DAY PERIOD GROUP COURSE TEACHER ROOM\n";for(auto l:result)cout<<day(l.slot)<<" "<<l.slot%periods+1<<" "<<groups[l.group].id<<" "<<courses[l.course].id<<" "<<teachers[l.teacher].id<<" "<<rooms[l.room].id<<"\n";}
void verify(){int errors=0;for(int i=0;i<(int)plan.size();i++){auto a=plan[i];if(rooms[a.room].seats<groups[a.group].size){errors++;cout<<"Room too small!\n";}for(int j=i+1;j<(int)plan.size();j++){auto b=plan[j];if(a.slot==b.slot&&(a.teacher==b.teacher||a.group==b.group||a.room==b.room)){errors++;cout<<"Conflict between lectures "<<i+1<<" and "<<j+1<<"\n";}}}cout<<(errors?"INVALID":"VALID")<<": "<<errors<<" conflicts or capacity errors.\n";}
void faculty(){for(auto &c:courses)cout<<c.id<<" -> "<<(c.teacher<0?"UNASSIGNED":teachers[c.teacher].id)<<"\n";}
void exportCSV(){ofstream f("timetable.csv");f<<"Day,Period,Group,Course,Teacher,Room\n";for(auto l:plan)f<<day(l.slot)<<","<<l.slot%periods+1<<","<<groups[l.group].id<<","<<courses[l.course].id<<","<<teachers[l.teacher].id<<","<<rooms[l.room].id<<"\n";cout<<"Saved timetable.csv\n";}
int main(int argc,char**argv){cout<<"SlotSmith - University Timetable Allocation (C++17)\n";string path=argc>1?argv[1]:"data/sample_term.txt";if(!load(path))cout<<"Tip: run from SlotSmith folder.\n";while(true){cout<<"\n1 Load data  2 Build timetable  3 Show timetable\n4 Verify     5 Teacher allocation 6 Export CSV  0 Exit\nChoice: ";int op;if(!(cin>>op))break;if(op==0)break;if(op==1){cout<<"File path: ";string p;cin>>p;load(p);}else if(op==2)build();else if(op==3){cout<<"Group/teacher/room code: ";string code;cin>>code;show(code);}else if(op==4)verify();else if(op==5)faculty();else if(op==6)exportCSV();else cout<<"Invalid choice.\n";}}

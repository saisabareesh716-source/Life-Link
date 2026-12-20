#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_DASH 101
#define ID_REGISTER 102
#define ID_DONORS 103
#define ID_SEARCH 104
#define ID_STOCK 105
#define ID_UPDATE 106
#define ID_DONATE 107
#define ID_HISTORY 108
#define ID_REQUEST 109
#define ID_REQUESTS 110
#define ID_ACTION 111
#define ID_CLEAR 112
#define ID_ID 201
#define ID_NAME 202
#define ID_AGE 203
#define ID_PHONE 204
#define ID_GROUP 205
#define ID_UNITS 206
#define ID_DATE 207
#define ID_EXTRA 208
#define ID_OUTPUT 209

static HINSTANCE gInst;
static HWND gMain, gTitle, gSubtitle, gPanelTitle, gAction, gClear, gOutput, gWatermark;
static HWND gBrandTitle, gWorkspace, gDisclaimer;
static HWND dashDesc[12];
static HWND fields[8], labels[8], navButtons[10];
static int currentMode = ID_DASH;
static HWND dashCards[12];
static HFONT fontTitle, fontBody, fontSmall, fontButton, fontCardTitle, fontCardDesc, fontOutput;
static HBRUSH brushWindow, brushSidebar, brushWhite, brushEdit, brushAccent;
static COLORREF C_BG = RGB(246,248,251);
static COLORREF C_NAVY = RGB(30,41,59);
static COLORREF C_RED = RGB(190,38,58);
static COLORREF C_MUTED = RGB(112,122,136);
static COLORREF C_BORDER = RGB(226,231,237);
static COLORREF C_WHITE = RGB(255,255,255);

static const char *fieldNames[8] = {
    "Donor / Request ID", "Name / Hospital", "Age", "Phone",
    "Blood group", "Units", "Date (DD-MM-YYYY)", "ID type (1=Govt ID, 2=College ID)"
};

static void setText(HWND h, const char *s) { SetWindowTextA(h, s ? s : ""); }
static void getText(HWND h, char *buf, int n) { GetWindowTextA(h, buf, n); }
static int getInt(HWND h) { char b[64]; getText(h,b,sizeof(b)); return atoi(b); }

static void output(const char *s) { setText(gOutput, s); }
static void append(char *dst, size_t cap, const char *src) {
    size_t n = strlen(dst);
    if (n < cap - 1) strncat(dst, src, cap - n - 1);
}
static void clearFields(void) {
    int i; for (i=0;i<8;i++) setText(fields[i], "");
}
static void placeField(int index, int x, int y, int labelWidth, int editWidth) {
    SetWindowPos(labels[index],NULL,x,y,labelWidth,24,SWP_NOZORDER|SWP_NOACTIVATE);
    SetWindowPos(fields[index],NULL,x,y+27,editWidth,34,SWP_NOZORDER|SWP_NOACTIVATE);
}
static void arrangeForm(int mode) {
    /* Each form uses a deliberate grid instead of leaving controls in the
       generic eight-field positions. */
    if(mode==ID_REGISTER) {
        placeField(0,270,145,350,350); placeField(1,675,145,350,350);
        placeField(2,270,218,350,350); placeField(3,675,218,350,350);
        placeField(4,270,291,350,350); placeField(5,675,291,350,350);
        placeField(6,270,364,350,350); placeField(7,675,364,350,350);
        SetWindowPos(gAction,NULL,270,445,205,42,SWP_NOZORDER|SWP_NOACTIVATE);
        SetWindowPos(gClear,NULL,490,445,150,42,SWP_NOZORDER|SWP_NOACTIVATE);
    } else if(mode==ID_UPDATE) {
        placeField(4,270,190,350,350); placeField(5,675,190,350,350);
        placeField(7,270,275,350,350);
        SetWindowPos(gAction,NULL,270,365,205,42,SWP_NOZORDER|SWP_NOACTIVATE);
        SetWindowPos(gClear,NULL,490,365,150,42,SWP_NOZORDER|SWP_NOACTIVATE);
    } else if(mode==ID_DONATE) {
        placeField(0,270,190,350,350); placeField(5,675,190,350,350);
        placeField(6,270,275,350,350);
        SetWindowPos(gAction,NULL,270,365,205,42,SWP_NOZORDER|SWP_NOACTIVATE);
        SetWindowPos(gClear,NULL,490,365,150,42,SWP_NOZORDER|SWP_NOACTIVATE);
    } else if(mode==ID_SEARCH) {
        placeField(0,270,190,350,350); placeField(4,675,190,350,350);
        SetWindowPos(gAction,NULL,270,275,205,42,SWP_NOZORDER|SWP_NOACTIVATE);
        SetWindowPos(gClear,NULL,490,275,150,42,SWP_NOZORDER|SWP_NOACTIVATE);
    } else if(mode==ID_REQUEST) {
        placeField(0,270,145,350,350); placeField(1,675,145,350,350);
        placeField(4,270,218,350,350); placeField(5,675,218,350,350);
        SetWindowPos(gAction,NULL,270,300,205,42,SWP_NOZORDER|SWP_NOACTIVATE);
        SetWindowPos(gClear,NULL,490,300,150,42,SWP_NOZORDER|SWP_NOACTIVATE);
    }
}

static void showFields(int mode) {
    int i;
    for(i=0;i<8;i++) {
        ShowWindow(labels[i],SW_HIDE);
        ShowWindow(fields[i],SW_HIDE);
    }
    for(i=0;i<12;i++) {
        if(dashCards[i]) ShowWindow(dashCards[i], mode==ID_DASH ? SW_SHOW : SW_HIDE);
        if(dashDesc[i]) ShowWindow(dashDesc[i], mode==ID_DASH ? SW_SHOW : SW_HIDE);
    }
    ShowWindow(gAction, SW_HIDE);
    if(gClear) ShowWindow(gClear, SW_HIDE);

    if(mode==ID_REGISTER) {
        SetWindowTextA(labels[6],"ID card / College ID number");
        SetWindowTextA(labels[7],"ID type: 1 Govt ID / 2 College ID");
        for(i=0;i<8;i++) {
            ShowWindow(labels[i],SW_SHOW);
            ShowWindow(fields[i],SW_SHOW);
        }
        setText(gAction,"Register donor");
    } else if(mode==ID_SEARCH) {
        int ids[]={0,4};
        for(i=0;i<2;i++) {
            ShowWindow(labels[ids[i]],SW_SHOW);
            ShowWindow(fields[ids[i]],SW_SHOW);
        }
        setText(gAction,"Search donors");
    } else if(mode==ID_UPDATE) {
        int ids[]={4,5,7};
        SetWindowTextA(labels[7],"Operation: 1 = Add, 2 = Remove");
        for(i=0;i<3;i++) {
            ShowWindow(labels[ids[i]],SW_SHOW);
            ShowWindow(fields[ids[i]],SW_SHOW);
        }
        setText(gAction,"Update stock");
    } else if(mode==ID_DONATE) {
        int ids[]={0,5,6};
        SetWindowTextA(labels[6],"Date (DD-MM-YYYY)");
        for(i=0;i<3;i++) {
            ShowWindow(labels[ids[i]],SW_SHOW);
            ShowWindow(fields[ids[i]],SW_SHOW);
        }
        setText(gAction,"Record donation");
    } else if(mode==ID_REQUEST) {
        int ids[]={0,1,4,5};
        for(i=0;i<4;i++) {
            ShowWindow(labels[ids[i]],SW_SHOW);
            ShowWindow(fields[ids[i]],SW_SHOW);
        }
        setText(gAction,"Submit request");
    }
    if(mode==ID_REGISTER || mode==ID_SEARCH || mode==ID_UPDATE ||
       mode==ID_DONATE || mode==ID_REQUEST) {
        ShowWindow(gAction,SW_SHOW);
        if(gClear) ShowWindow(gClear,SW_SHOW);
        arrangeForm(mode);
    }
}
static void setMode(int mode) {
    currentMode=mode; clearFields(); showFields(mode);
    switch(mode) {
    case ID_DASH:
        setText(gPanelTitle,"Dashboard");
        output("Welcome to Blood Bank & Donor Management System.\r\n\r\nChoose a module from the left menu.\r\n\r\nThis is an educational software demonstration. Actual donor eligibility, blood collection and transfusion compatibility must be assessed by qualified medical professionals.");
        break;
    case ID_REGISTER: setText(gPanelTitle,"Donor Registration"); output("Enter the donor details. ID type: enter 1 for a Government/other ID card, or 2 for a College ID. Then click Register donor."); break;
    case ID_DONORS: setText(gPanelTitle,"Registered Donors"); break;
    case ID_SEARCH: setText(gPanelTitle,"Search Donor"); output("Enter a donor ID OR a blood group (for example O+) and click Search."); break;
    case ID_STOCK: setText(gPanelTitle,"Blood Stock"); break;
    case ID_UPDATE: setText(gPanelTitle,"Update Blood Stock"); output("Enter a blood group (A+, A-, B+, B-, AB+, AB-, O+ or O-), the number of units, and Operation: 1 = Add stock, 2 = Remove stock."); break;
    case ID_DONATE: setText(gPanelTitle,"Record Donation"); output("Enter the registered Donor ID, number of units, and donation date in DD-MM-YYYY format. This is an educational simulation."); break;
    case ID_HISTORY: setText(gPanelTitle,"Donation History"); break;
    case ID_REQUEST: setText(gPanelTitle,"Emergency Blood Request"); output("Enter request ID, hospital/requester, blood group and required units."); break;
    case ID_REQUESTS: setText(gPanelTitle,"Blood Requests"); break;
    }
    if(mode==ID_DONORS||mode==ID_STOCK||mode==ID_HISTORY||mode==ID_REQUESTS) {
        /* refresh these report pages immediately */
        SendMessage(gMain,WM_COMMAND,MAKEWPARAM(ID_ACTION,BN_CLICKED),(LPARAM)gAction);
    }
}

static int validGroup(const char *g) {
    const char *a[]={"A+","A-","B+","B-","AB+","AB-","O+","O-"};
    int i; for(i=0;i<8;i++) if(strcmp(g,a[i])==0) return 1; return 0;
}
static int stockGet(const char *group) {
    FILE *f=fopen("stock.txt","r"); char g[8]; int u,found=0;
    if(!f) return 0;
    while(fscanf(f,"%7s %d",g,&u)==2) if(strcmp(g,group)==0) {found=u;break;}
    fclose(f); return found;
}
static int stockChange(const char *group,int delta) {
    const char *groups[]={"A+","A-","B+","B-","AB+","AB-","O+","O-"};
    int vals[8]={0},i,u; char g[8]; FILE *f=fopen("stock.txt","r");
    if(!validGroup(group)) return 0;
    if(f) { for(i=0;i<8 && fscanf(f,"%7s %d",g,&u)==2;i++) { int j; for(j=0;j<8;j++) if(strcmp(g,groups[j])==0) vals[j]=u; } fclose(f); }
    for(i=0;i<8;i++) if(strcmp(group,groups[i])==0) break;
    if(i==8 || vals[i]+delta<0) return 0;
    vals[i]+=delta; f=fopen("stock.txt","w"); if(!f)return 0;
    for(i=0;i<8;i++) fprintf(f,"%s %d\n",groups[i],vals[i]);
    fclose(f); return 1;
}
static void ensureStock(void) {
    FILE *f=fopen("stock.txt","r");
    if(f) {fclose(f);return;}
    f=fopen("stock.txt","w");
    if(f) {fprintf(f,"A+ 0\nA- 0\nB+ 0\nB- 0\nAB+ 0\nAB- 0\nO+ 0\nO- 0\n");fclose(f);}
}
static void doAction(void) {
    char id[64],name[100],age[32],phone[40],group[16],units[32],date[40],extra[40];
    char result[12000]=""; FILE *f; int n,i,found=0;
    getText(fields[0],id,sizeof(id)); getText(fields[1],name,sizeof(name));
    getText(fields[2],age,sizeof(age)); getText(fields[3],phone,sizeof(phone));
    getText(fields[4],group,sizeof(group)); getText(fields[5],units,sizeof(units));
    getText(fields[6],date,sizeof(date)); getText(fields[7],extra,sizeof(extra));
    if(currentMode==ID_REGISTER) {
        int donorID=atoi(id),a=atoi(age),type=atoi(extra); char line[512],identity[40];
        if(donorID<=0||!name[0]||a<18||a>65||!validGroup(group)||!phone[0]||(type!=1&&type!=2)) {output("Please enter valid details. Age must be 18-65 for this classroom demo; choose a valid blood group. ID type must be 1 (Government/other ID) or 2 (College ID).");return;}
        f=fopen("donors.txt","r");
        if(f) { while(fgets(line,sizeof(line),f)) {int old=atoi(line); if(old==donorID){found=1;break;}} fclose(f); }
        if(found){output("That donor ID already exists.");return;}
        strcpy(identity,phone); (void)identity;
        f=fopen("donors.txt","a"); if(!f){output("Could not open donors.txt. Check folder permissions.");return;}
        fprintf(f,"%d|%s|%d|%s|%s|%d|%s\n",donorID,name,a,phone,group,type,date);
        fclose(f); output("Donor registered successfully."); clearFields(); return;
    }
    if(currentMode==ID_SEARCH) {
        f=fopen("donors.txt","r"); if(!f){output("No donor records found.");return;}
        while(fgets(result,sizeof(result),f)) { /* use a separate line buffer below */ break; }
        fclose(f); result[0]='\0';
        f=fopen("donors.txt","r"); if(!f){output("No donor records found.");return;}
        { char line[512]; while(fgets(line,sizeof(line),f)) {
            int did,da,typ; char dn[60],dp[20],dg[4],di[25];
            if(sscanf(line,"%d|%59[^|]|%d|%19[^|]|%3[^|]|%d|%24[^\n]",&did,dn,&da,dp,dg,&typ,di)==7) {
                if((id[0]&&atoi(id)>0&&did==atoi(id)) || (group[0]&&strcmp(group,dg)==0)) {
                    char row[300]; snprintf(row,sizeof(row),"ID: %d | %s | Age: %d | Phone: %s | Group: %s\r\n",did,dn,da,dp,dg); append(result,sizeof(result),row); found++;
                }
            }
        }} fclose(f);
        if(!found) strcpy(result,"No matching donor found. Enter donor ID or blood group.");
        output(result); return;
    }
    if(currentMode==ID_UPDATE) {
        int q=atoi(units),op=atoi(extra);
        if(q<=0||(op!=1&&op!=2)){output("Enter positive units and operation 1 (add) or 2 (remove) in the last field.");return;}
        if(stockChange(group,op==1?q:-q)) output("Blood stock updated successfully.");
        else output("Update failed. Check the blood group and available units.");
        return;
    }
    if(currentMode==ID_DONATE) {
        int did=atoi(id),q=atoi(units); char dg[8]=""; char line[512];
        f=fopen("donors.txt","r"); if(f){while(fgets(line,sizeof(line),f)){int x,a,t;char nm[60],ph[20],gr[4],ident[25];if(sscanf(line,"%d|%59[^|]|%d|%19[^|]|%3[^|]|%d|%24[^\n]",&x,nm,&a,ph,gr,&t,ident)==7&&x==did){strcpy(dg,gr);break;}}fclose(f);}
        if(!dg[0]||q<=0||!date[0]){output("Donor not found, or invalid units/date.");return;}
        f=fopen("donations.txt","a"); if(!f){output("Could not open donations.txt.");return;}
        fprintf(f,"%d|%s|%d|%s\n",did,dg,q,date);fclose(f);
        if(!stockChange(dg,q)){output("Donation saved but stock update failed. Please check stock.txt.");return;}
        output("Donation recorded and simulated stock updated.");return;
    }
    if(currentMode==ID_REQUEST) {
        int rid=atoi(id),q=atoi(units),avail; const char *status;
        if(rid<=0||!name[0]||!validGroup(group)||q<=0){output("Enter a positive request ID, requester name, valid blood group and positive units.");return;}
        avail=stockGet(group); status=avail>=q?"FULFILLED":"PENDING";
        if(avail>=q&&!stockChange(group,-q)){output("Could not update stock; request not saved.");return;}
        f=fopen("requests.txt","a"); if(!f){output("Could not open requests.txt.");return;}
        fprintf(f,"%d|%s|%s|%d|%s\n",rid,name,group,q,status);fclose(f);
        snprintf(result,sizeof(result),"Request saved as %s.\r\nAvailable before request: %d units.\r\nClinical verification is required for every real request.",status,avail); output(result);return;
    }
    if(currentMode==ID_DONORS) {
        f=fopen("donors.txt","r"); if(!f){output("No donor records found.");return;}
        {char line[512];while(fgets(line,sizeof(line),f))append(result,sizeof(result),line);}fclose(f);
        if(!result[0])strcpy(result,"No donor records found."); output(result);return;
    }
    if(currentMode==ID_STOCK) {
        const char *gs[]={"A+","A-","B+","B-","AB+","AB-","O+","O-"}; char row[100]; ensureStock();
        for(i=0;i<8;i++){snprintf(row,sizeof(row),"%-5s : %d units\r\n",gs[i],stockGet(gs[i]));append(result,sizeof(result),row);} output(result);return;
    }
    if(currentMode==ID_HISTORY) {
        f=fopen("donations.txt","r"); if(!f){output("No donation history available.");return;}
        {char line[512];while(fgets(line,sizeof(line),f))append(result,sizeof(result),line);}fclose(f);
        if(!result[0])strcpy(result,"No donation records found.");output(result);return;
    }
    if(currentMode==ID_REQUESTS) {
        f=fopen("requests.txt","r"); if(!f){output("No blood requests available.");return;}
        {char line[512];while(fgets(line,sizeof(line),f))append(result,sizeof(result),line);}fclose(f);
        if(!result[0])strcpy(result,"No request records found.");output(result);return;
    }
    (void)n;
}

static HWND makeControl(const char *cls,const char *text,DWORD style,
                        int x,int y,int w,int h,int id) {
    return CreateWindowExA(0,cls,text,WS_CHILD|WS_VISIBLE|style,
        x,y,w,h,gMain,(HMENU)(INT_PTR)id,gInst,NULL);
}

static void setFont(HWND h, HFONT f) {
    if(h && f) SendMessage(h,WM_SETFONT,(WPARAM)f,TRUE);
}

static void nav(int id,const char *caption,int y) {
    navButtons[id-ID_DASH] =
        makeControl("BUTTON",caption,BS_PUSHBUTTON|BS_OWNERDRAW|WS_TABSTOP|BS_NOTIFY,18,y,190,38,id);
    setFont(navButtons[id-ID_DASH],fontButton);
}

static HWND makeCard(const char *caption,const char *value,int x,int y,int w,int h,int index) {
    dashDesc[index]=makeControl("STATIC",value,SS_LEFT|SS_NOPREFIX,
        x+14,y+39,w-28,24,0);
    setFont(dashDesc[index],fontCardDesc);
    return makeControl("STATIC",caption,SS_LEFT|SS_NOPREFIX,
        x+14,y+12,w-28,24,0);
}

static void createUI(HWND hwnd) {
    int i;
    const char *groups[8]={"A+","A-","B+","B-","AB+","AB-","O+","O-"};
    gMain=hwnd;

    fontTitle=CreateFontA(27,0,0,0,FW_BOLD,FALSE,FALSE,FALSE,
        DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,"Segoe UI");
    fontBody=CreateFontA(16,0,0,0,FW_SEMIBOLD,FALSE,FALSE,FALSE,
        DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,"Segoe UI");
    fontSmall=CreateFontA(13,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,
        DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,"Segoe UI");
    fontButton=CreateFontA(15,0,0,0,FW_SEMIBOLD,FALSE,FALSE,FALSE,
        DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,"Segoe UI");
    fontCardTitle=CreateFontA(15,0,0,0,FW_BOLD,FALSE,FALSE,FALSE,
        DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,"Segoe UI");
    fontOutput=CreateFontA(16,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,
        DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,"Segoe UI");
    fontCardDesc=CreateFontA(12,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,
        DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,"Segoe UI");

    brushWindow=CreateSolidBrush(C_BG);
    brushSidebar=CreateSolidBrush(C_WHITE);
    brushWhite=CreateSolidBrush(C_WHITE);
    brushEdit=CreateSolidBrush(RGB(255,255,255));
    brushAccent=CreateSolidBrush(RGB(253,237,240));

    /* Sidebar branding */
    {
        HWND h;
        gBrandTitle=makeControl("STATIC","LIFE LINK",SS_LEFT,24,20,190,34,0);
        setFont(gBrandTitle,fontTitle);
        h=makeControl("STATIC","BLOOD BANK MANAGEMENT",SS_LEFT,25,57,190,22,0);
        setFont(h,fontSmall);
        gWorkspace=makeControl("STATIC","WORKSPACE",SS_LEFT|SS_CENTERIMAGE,
            20,105,200,27,0);
        setFont(gWorkspace,fontSmall);
    }

    nav(ID_DASH,"Dashboard",143);
    nav(ID_REGISTER,"Register Donor",188);
    nav(ID_DONORS,"All Donors",233);
    nav(ID_SEARCH,"Search Donor",278);
    nav(ID_STOCK,"Blood Stock",323);
    nav(ID_UPDATE,"Update Stock",368);
    nav(ID_DONATE,"Record Donation",413);
    nav(ID_HISTORY,"Donation History",458);
    nav(ID_REQUEST,"Emergency Request",503);
    nav(ID_REQUESTS,"All Requests",548);

    {
        HWND h=makeControl("STATIC","LIFE LINK  |  DONOR & INVENTORY MANAGEMENT",
            SS_LEFT,250,24,900,30,0);
        setFont(h,fontSmall);
    }
    gPanelTitle=makeControl("STATIC","Blood Bank Overview",SS_LEFT,
        250,65,850,40,0);
    setFont(gPanelTitle,fontTitle);

    dashCards[0]=makeCard("AVAILABLE UNITS","Live stock overview",250,118,205,72,0);
    dashCards[1]=makeCard("EXPIRING SOON","Check inventory dates",470,118,205,72,1);
    dashCards[2]=makeCard("OPEN REQUESTS","Request management",690,118,205,72,2);
    dashCards[3]=makeCard("TOTAL DONORS","Registered donors",910,118,205,72,3);
    for(i=0;i<4;i++) setFont(dashCards[i],fontCardTitle);

    for(i=0;i<8;i++) {
        int col=i%4,row=i/4;
        dashCards[4+i]=makeControl("STATIC",groups[i],SS_LEFT|SS_NOPREFIX,
            264+col*220,224+row*125,177,26,0);
        dashDesc[4+i]=makeControl("STATIC","Blood component inventory",
            SS_LEFT|SS_NOPREFIX,264+col*220,258+row*125,177,24,0);
        setFont(dashCards[4+i],fontCardTitle);
        setFont(dashDesc[4+i],fontCardDesc);
    }

    for(i=0;i<8;i++) {
        int col=i%2,row=i/2;
        int x=270+col*405,y=145+row*76;
        labels[i]=makeControl("STATIC",fieldNames[i],SS_LEFT,x,y,190,22,0);
        fields[i]=makeControl("EDIT","",WS_BORDER|ES_AUTOHSCROLL|WS_TABSTOP,
            x,y+25,350,32,200+i);
        setFont(labels[i],fontSmall);
        setFont(fields[i],fontBody);
    }

    gAction=makeControl("BUTTON","Submit",BS_OWNERDRAW|WS_TABSTOP,
        270,465,190,42,ID_ACTION);
    setFont(gAction,fontButton);
    {
        gClear=makeControl("BUTTON","Clear fields",BS_OWNERDRAW|WS_TABSTOP,
            475,465,150,42,ID_CLEAR);
        setFont(gClear,fontButton);
    }
    gOutput=makeControl("EDIT","Welcome to Life Link. Select a module from the sidebar.",
        WS_BORDER|ES_MULTILINE|ES_AUTOVSCROLL|ES_READONLY|WS_VSCROLL,
        270,520,900,145,ID_OUTPUT);
    setFont(gOutput,fontOutput);
    gDisclaimer=makeControl("STATIC",
        "Educational demonstration only. Real blood services require qualified medical oversight.",
        SS_LEFT,270,682,850,22,0);
    setFont(gDisclaimer,fontSmall);
    gWatermark=makeControl("STATIC","Nexus",SS_RIGHT,1110,710,95,22,0);
    setFont(gWatermark,fontBody);
    showFields(ID_DASH);
}

static void drawOwnerButton(const DRAWITEMSTRUCT *dis) {
    HDC dc=dis->hDC;
    RECT r=dis->rcItem;
    BOOL selected=(dis->itemState & ODS_SELECTED)!=0;
    BOOL active=((int)dis->CtlID==currentMode);
    COLORREF fill,txt;
    HBRUSH b;
    char caption[128];

    if(dis->CtlID==ID_ACTION) fill=C_RED;
    else if(dis->CtlID==ID_CLEAR) fill=RGB(235,239,244);
    else if(active) fill=RGB(252,235,238);
    else if(selected) fill=RGB(242,244,247);
    else fill=C_WHITE;

    txt=(dis->CtlID==ID_ACTION)?C_WHITE:(active?C_RED:C_NAVY);
    b=CreateSolidBrush(fill);
    FillRect(dc,&r,b);
    DeleteObject(b);

    if(dis->CtlID==ID_ACTION || active) {
        HPEN pen=CreatePen(PS_SOLID,1,active?RGB(244,205,212):C_RED);
        HGDIOBJ oldPen=SelectObject(dc,pen);
        HGDIOBJ oldBrush=SelectObject(dc,GetStockObject(NULL_BRUSH));
        RoundRect(dc,r.left+1,r.top+1,r.right-1,r.bottom-1,10,10);
        SelectObject(dc,oldPen);
        SelectObject(dc,oldBrush);
        DeleteObject(pen);
    }

    GetWindowTextA(dis->hwndItem,caption,sizeof(caption));
    SetBkMode(dc,TRANSPARENT);
    SetTextColor(dc,txt);
    SelectObject(dc,fontButton);
    DrawTextA(dc,caption,-1,&r,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
}

static LRESULT CALLBACK WndProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    switch(msg) {
    case WM_CREATE:
        createUI(hwnd);
        ensureStock();
        return 0;

    case WM_DRAWITEM:
        drawOwnerButton((const DRAWITEMSTRUCT*)lp);
        return TRUE;

    case WM_SIZE:
        if(gWatermark) {
            RECT cr;
            GetClientRect(hwnd,&cr);
            SetWindowPos(gWatermark,NULL,cr.right-115,cr.bottom-30,95,22,
                SWP_NOZORDER|SWP_NOACTIVATE);
        }
        return 0;

    case WM_CTLCOLORSTATIC: {
        HDC dc=(HDC)wp;
        HWND control=(HWND)lp;
        int i;
        SetBkMode(dc,TRANSPARENT);
        if(control==gWatermark) {
            SetTextColor(dc,RGB(205,210,218));
            return (LRESULT)brushWindow;
        }
        if(control==gBrandTitle) {
            SetTextColor(dc,C_RED);
            return (LRESULT)brushSidebar;
        }
        if(control==gWorkspace) {
            SetTextColor(dc,C_RED);
            SetBkColor(dc,RGB(253,237,240));
            return (LRESULT)brushAccent;
        }
        if(control==gDisclaimer) {
            SetTextColor(dc,C_MUTED);
            return (LRESULT)brushWindow;
        }
        SetTextColor(dc,(control==gPanelTitle)?C_NAVY:C_MUTED);
        for(i=0;i<12;i++) {
            if(control==dashCards[i]) {
                SetTextColor(dc,C_NAVY);
                return (LRESULT)brushWhite;
            }
            if(control==dashDesc[i]) {
                SetTextColor(dc,C_MUTED);
                return (LRESULT)brushWhite;
            }
        }
        return (LRESULT)brushWindow;
    }

    case WM_CTLCOLOREDIT: {
        HDC dc=(HDC)wp;
        SetTextColor(dc,C_NAVY);
        SetBkColor(dc,RGB(255,255,255));
        return (LRESULT)brushEdit;
    }

    case WM_COMMAND:
        /* Handle navigation only when the actual sidebar button is clicked.
           Checking both the notification code and child HWND avoids treating
           unrelated controls as navigation commands. */
        if(HIWORD(wp)==BN_CLICKED && lp!=0) {
            int navIndex;
            HWND clicked=(HWND)lp;
            for(navIndex=0; navIndex<10; navIndex++) {
                if(clicked==navButtons[navIndex]) {
                    int targetMode=ID_DASH+navIndex;
                    setMode(targetMode);
                    SetFocus(clicked);
                    InvalidateRect(hwnd,NULL,FALSE);
                    UpdateWindow(hwnd);
                    return 0;
                }
            }
        }
        if(LOWORD(wp)==ID_ACTION && HIWORD(wp)==BN_CLICKED) {
            doAction();
            return 0;
        }
        if(LOWORD(wp)==ID_CLEAR && HIWORD(wp)==BN_CLICKED) {
            clearFields();
            return 0;
        }
        break;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc=BeginPaint(hwnd,&ps);
        RECT r,side;
        HPEN pen;
        HGDIOBJ old;
        GetClientRect(hwnd,&r);
        FillRect(dc,&r,brushWindow);
        side.left=0; side.top=0; side.right=225; side.bottom=r.bottom;
        FillRect(dc,&side,brushSidebar);

        pen=CreatePen(PS_SOLID,1,C_BORDER);
        old=SelectObject(dc,pen);
        MoveToEx(dc,224,0,NULL);
        LineTo(dc,224,r.bottom);
        SelectObject(dc,old);
        DeleteObject(pen);

        {
            RECT accent={0,0,5,r.bottom};
            HBRUSH red=CreateSolidBrush(C_RED);
            FillRect(dc,&accent,red);
            DeleteObject(red);
        }
        if(currentMode==ID_DASH) {
            int k;
            HBRUSH cardBrush=CreateSolidBrush(C_WHITE);
            HPEN cardPen=CreatePen(PS_SOLID,1,C_BORDER);
            HGDIOBJ oldPen=SelectObject(dc,cardPen);
            HGDIOBJ oldBrush=SelectObject(dc,cardBrush);
            for(k=0;k<4;k++) {
                int x=250+k*220;
                RoundRect(dc,x,118,x+205,190,12,12);
            }
            for(k=0;k<8;k++) {
                int col=k%4,row=k/4;
                int x=250+col*220,y=210+row*125;
                RoundRect(dc,x,y,x+205,y+108,12,12);
            }
            SelectObject(dc,oldPen);
            SelectObject(dc,oldBrush);
            DeleteObject(cardPen);
            DeleteObject(cardBrush);
        }
        EndPaint(hwnd,&ps);
        return 0;
    }

    case WM_DESTROY:
        if(fontTitle) DeleteObject(fontTitle);
        if(fontBody) DeleteObject(fontBody);
        if(fontSmall) DeleteObject(fontSmall);
        if(fontButton) DeleteObject(fontButton);
        if(fontCardTitle) DeleteObject(fontCardTitle);
        if(fontCardDesc) DeleteObject(fontCardDesc);
        if(fontOutput) DeleteObject(fontOutput);
        if(brushWindow) DeleteObject(brushWindow);
        if(brushSidebar) DeleteObject(brushSidebar);
        if(brushWhite) DeleteObject(brushWhite);
        if(brushEdit) DeleteObject(brushEdit);
        if(brushAccent) DeleteObject(brushAccent);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd,msg,wp,lp);
}

int WINAPI WinMain(HINSTANCE hInst,HINSTANCE prev,LPSTR cmd,int show) {
    WNDCLASSA wc;
    MSG msg;
    (void)prev;
    (void)cmd;
    gInst=hInst;
    memset(&wc,0,sizeof(wc));
    wc.lpfnWndProc=WndProc;
    wc.hInstance=hInst;
    wc.lpszClassName="LifeLinkBloodBankWindow";
    wc.hCursor=LoadCursor(NULL,IDC_ARROW);
    wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);
    wc.hIcon=LoadIcon(NULL,IDI_APPLICATION);
    if(!RegisterClassA(&wc)) return 0;

    gMain=CreateWindowExA(0,wc.lpszClassName,
        "Life Link - Blood Bank Management System",
        WS_OVERLAPPEDWINDOW|WS_VISIBLE,
        CW_USEDEFAULT,CW_USEDEFAULT,1240,790,
        NULL,NULL,hInst,NULL);
    if(!gMain) return 0;

    ShowWindow(gMain,show);
    UpdateWindow(gMain);
    while(GetMessage(&msg,NULL,0,0)>0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}

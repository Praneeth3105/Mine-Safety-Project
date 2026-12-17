import random, csv, joblib
from pathlib import Path
from sklearn.ensemble import RandomForestClassifier
from sklearn.model_selection import train_test_split
from sklearn.metrics import classification_report
BASE=Path(__file__).resolve().parent
r=random.Random(42)
X=[]; y=[]
for _ in range(5000):
    a,b,c=r.randint(0,4095),r.randint(0,4095),r.uniform(0,6)
    label='HIGH RESPONSE' if a>=2000 or b>=2000 or c>=2.5 else 'CAUTION' if a>=1600 or b>=1600 or c>=1.8 else 'LOW RESPONSE'
    X.append([a,b,c]); y.append(label)
with (BASE/'synthetic_dataset.csv').open('w',newline='') as f:
    w=csv.writer(f); w.writerow(['mq2','mq135','acceleration','label']); w.writerows([*x,z] for x,z in zip(X,y))
a,b,c,d=train_test_split(X,y,test_size=.2,random_state=42,stratify=y)
m=RandomForestClassifier(n_estimators=60,max_depth=12,random_state=42,n_jobs=1).fit(a,c)
print(classification_report(d,m.predict(b)))
joblib.dump(m,BASE/'model.joblib')

/*
 * ============================================================
 *  RESUME SEARCH SYSTEM - C++ Backend
 *  Generates 100 resumes and provides fast skill-based search
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <iomanip>
#include <filesystem>
#include <cctype>
#include <cstdlib>

namespace fs = std::filesystem;

// ─────────────────────────────────────────────
//  DATA STRUCTURES
// ─────────────────────────────────────────────

struct WorkExperience {
    std::string company;
    std::string role;
    std::string duration;
    std::string description;
};

struct Resume {
    int id;
    std::string filename;
    std::string name;
    std::string email;
    std::string phone;
    std::string location;
    std::string summary;
    std::vector<std::string> skills;
    std::vector<WorkExperience> experience;
    std::string education;
    int yearsExperience;
};

// ─────────────────────────────────────────────
//  SAMPLE DATA POOLS
// ─────────────────────────────────────────────

const std::vector<std::string> FIRST_NAMES = {
    "Aarav","Ananya","Arjun","Priya","Rahul","Sneha","Vikram","Neha","Ravi","Pooja",
    "Amit","Kavya","Rohit","Divya","Suresh","Meera","Karan","Tanya","Nikhil","Anjali",
    "Deepak","Simran","Manish","Ritika","Sanjay","Nisha","Tarun","Shweta","Varun","Isha",
    "Akash","Preeti","Gaurav","Sunita","Vikas","Komal","Sachin","Pallavi","Aditya","Swati",
    "Tushar","Rashmi","Naveen","Monika","Pankaj","Chetna","Vivek","Geeta","Ashish","Jyoti"
};

const std::vector<std::string> LAST_NAMES = {
    "Sharma","Verma","Singh","Gupta","Kumar","Patel","Shah","Mehta","Joshi","Rao",
    "Nair","Iyer","Reddy","Pillai","Mishra","Dubey","Pandey","Tiwari","Srivastava","Chauhan",
    "Yadav","Bansal","Agarwal","Saxena","Chandra","Bose","Das","Ghosh","Sen","Mukherjee"
};

const std::vector<std::string> CITIES = {
    "Bangalore","Mumbai","Delhi","Hyderabad","Chennai","Pune","Kolkata","Ahmedabad",
    "Jaipur","Noida","Gurgaon","Chandigarh","Ludhiana","Surat","Kochi"
};

const std::vector<std::string> COMPANIES = {
    "Infosys","TCS","Wipro","HCL Technologies","Tech Mahindra","Accenture","IBM India",
    "Cognizant","Capgemini","Mphasis","Hexaware","Mindtree","L&T Infotech","NIIT Technologies",
    "Persistent Systems","Zensar","Cyient","KPIT","Birlasoft","Mastech Digital"
};

const std::vector<std::string> EDUCATION_LIST = {
    "B.Tech in Computer Science, IIT Delhi (2018)",
    "B.E. in Information Technology, BITS Pilani (2017)",
    "MCA, NIT Trichy (2019)",
    "B.Tech in ECE, VIT Vellore (2016)",
    "B.Sc. Computer Science, Delhi University (2018)",
    "M.Tech in Software Engineering, IIIT Hyderabad (2020)",
    "B.Tech in CSE, Amity University (2019)",
    "BCA + MCA, Symbiosis Institute (2018)",
    "B.Tech in IT, SRM University (2017)",
    "M.Sc. Data Science, IISc Bangalore (2021)"
};

// ─────────────────────────────────────────────
//  SKILL PROFILES (role → skill sets)
// ─────────────────────────────────────────────

struct RoleProfile {
    std::string title;
    std::vector<std::string> skills;
};

const std::vector<RoleProfile> ROLE_PROFILES = {
    {
        "Python Developer",
        {"Python","Django","Flask","FastAPI","REST APIs","PostgreSQL","Redis","Docker",
         "Git","NumPy","Pandas","SQLAlchemy","Celery","Linux","AWS"}
    },
    {
        "Full Stack Python Developer",
        {"Python","Django","React","JavaScript","HTML","CSS","PostgreSQL","Docker",
         "Git","REST APIs","Redis","AWS","Bootstrap","TypeScript","Nginx"}
    },
    {
        "Data Scientist",
        {"Python","Machine Learning","TensorFlow","Scikit-learn","Pandas","NumPy",
         "Matplotlib","SQL","Statistics","Deep Learning","NLP","Jupyter","R","Keras","Tableau"}
    },
    {
        "ML Engineer",
        {"Python","TensorFlow","PyTorch","MLflow","Docker","Kubernetes","AWS SageMaker",
         "Scikit-learn","Pandas","FastAPI","Git","Linux","Spark","Airflow","NumPy"}
    },
    {
        "Java Developer",
        {"Java","Spring Boot","Hibernate","Maven","MySQL","REST APIs","Microservices",
         "Docker","Git","JUnit","Kafka","AWS","Redis","Angular","Linux"}
    },
    {
        "Frontend Developer",
        {"React","JavaScript","TypeScript","HTML5","CSS3","Redux","Webpack","Git",
         "Bootstrap","Tailwind CSS","Next.js","Vue.js","SASS","REST APIs","Figma"}
    },
    {
        "DevOps Engineer",
        {"Docker","Kubernetes","Jenkins","Terraform","AWS","Linux","Git","Ansible",
         "CI/CD","Prometheus","Grafana","Bash Scripting","Helm","Azure","Python"}
    },
    {
        "Android Developer",
        {"Kotlin","Java","Android SDK","XML","Firebase","REST APIs","Git","MVVM",
         "Jetpack Compose","Room DB","Retrofit","Coroutines","Gradle","SQLite","Dagger"}
    },
    {
        "Data Engineer",
        {"Python","Apache Spark","Hadoop","SQL","AWS","Airflow","Kafka","Hive",
         "Scala","ETL","Redshift","Databricks","Docker","Linux","Git"}
    },
    {
        "Cloud Architect",
        {"AWS","Azure","GCP","Terraform","Docker","Kubernetes","Linux","Python",
         "Networking","Security","CI/CD","Ansible","Jenkins","Microservices","IAM"}
    }
};

// ─────────────────────────────────────────────
//  HELPERS
// ─────────────────────────────────────────────

std::string toLower(const std::string& s) {
    std::string r = s;
    std::transform(r.begin(), r.end(), r.begin(), ::tolower);
    return r;
}

std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end   = s.find_last_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    return s.substr(start, end - start + 1);
}

// Simple deterministic "random" based on seed
int pseudoRand(int seed, int mod) {
    return ((seed * 1103515245 + 12345) & 0x7fffffff) % mod;
}

int pseudoRand2(int seed, int mod) {
    return ((seed * 214013 + 2531011) & 0x7fffffff) % mod;
}

// ─────────────────────────────────────────────
//  RESUME GENERATOR
// ─────────────────────────────────────────────

Resume generateResume(int id) {
    Resume r;
    r.id = id;

    // Name
    int fi = pseudoRand(id * 7 + 1, (int)FIRST_NAMES.size());
    int li = pseudoRand(id * 13 + 3, (int)LAST_NAMES.size());
    r.name = FIRST_NAMES[fi] + " " + LAST_NAMES[li];

    // Email
    std::string nameLower = toLower(FIRST_NAMES[fi]) + "." + toLower(LAST_NAMES[li]);
    std::vector<std::string> domains = {"gmail.com","yahoo.com","outlook.com","hotmail.com"};
    r.email = nameLower + std::to_string(id) + "@" + domains[pseudoRand(id, 4)];

    // Phone
    std::vector<std::string> prefixes = {"98","97","96","95","94","93","87","86","85","84"};
    int px = pseudoRand(id * 5, 10);
    r.phone = "+91-" + prefixes[px] + std::to_string(10000000 + pseudoRand2(id * 3, 89999999));

    // Location
    r.location = CITIES[pseudoRand(id * 11, (int)CITIES.size())];

    // Role profile
    int profileIdx = pseudoRand(id * 17, (int)ROLE_PROFILES.size());
    const RoleProfile& profile = ROLE_PROFILES[profileIdx];

    // Years of experience
    r.yearsExperience = 1 + pseudoRand(id * 19, 9);

    // Skills (take 6-10 from profile)
    int skillCount = 6 + pseudoRand(id * 23, 5);
    std::vector<std::string> allSkills = profile.skills;
    // Shuffle using seed
    for (int i = (int)allSkills.size()-1; i > 0; i--) {
        int j = pseudoRand(id * i + 7, i+1);
        std::swap(allSkills[i], allSkills[j]);
    }
    for (int i = 0; i < std::min(skillCount, (int)allSkills.size()); i++)
        r.skills.push_back(allSkills[i]);

    // Summary
    r.summary = "Experienced " + profile.title + " with " +
                std::to_string(r.yearsExperience) + " years of hands-on industry experience. " +
                "Passionate about building scalable, production-grade software solutions. " +
                "Strong background in " + r.skills[0] + ", " + r.skills[1] +
                ", and " + r.skills[2] + ".";

    // Work Experience
    int expCount = 1 + pseudoRand(id * 29, 3);
    int yearBase = 2024 - r.yearsExperience;
    for (int e = 0; e < expCount; e++) {
        WorkExperience we;
        we.company = COMPANIES[pseudoRand(id * (e+1) * 31, (int)COMPANIES.size())];
        we.role = profile.title;
        int dur = 1 + pseudoRand(id * (e+3) * 37, 3);
        we.duration = std::to_string(yearBase + e * dur) + " - " +
                      (e == expCount-1 ? "Present" : std::to_string(yearBase + (e+1) * dur));
        we.description = "Worked on enterprise-level projects using " +
                         r.skills[0] + " and " + r.skills[1] +
                         ". Led a team of " + std::to_string(2 + pseudoRand(id*e+41, 8)) +
                         " engineers to deliver features on time.";
        r.experience.push_back(we);
    }

    // Education
    r.education = EDUCATION_LIST[pseudoRand(id * 43, (int)EDUCATION_LIST.size())];

    // Filename
    std::string safeName = "";
    for (char c : r.name) {
        if (c == ' ') safeName += '_';
        else safeName += c;
    }
    r.filename = "resume_" + std::to_string(id) + "_" + safeName + ".txt";

    return r;
}

// ─────────────────────────────────────────────
//  WRITE RESUME TO FILE
// ─────────────────────────────────────────────

void writeResumeFile(const Resume& r, const std::string& dir) {
    std::ofstream f(dir + "/" + r.filename);
    f << "======================================================\n";
    f << "                        RESUME\n";
    f << "======================================================\n\n";
    f << "NAME            : " << r.name << "\n";
    f << "EMAIL           : " << r.email << "\n";
    f << "PHONE           : " << r.phone << "\n";
    f << "LOCATION        : " << r.location << "\n";
    f << "EXPERIENCE      : " << r.yearsExperience << " years\n\n";
    f << "------------------------------------------------------\n";
    f << "PROFESSIONAL SUMMARY\n";
    f << "------------------------------------------------------\n";
    f << r.summary << "\n\n";
    f << "------------------------------------------------------\n";
    f << "SKILLS\n";
    f << "------------------------------------------------------\n";
    for (auto& s : r.skills) f << "  • " << s << "\n";
    f << "\n";
    f << "------------------------------------------------------\n";
    f << "WORK EXPERIENCE\n";
    f << "------------------------------------------------------\n";
    for (auto& we : r.experience) {
        f << we.role << " | " << we.company << "\n";
        f << we.duration << "\n";
        f << we.description << "\n\n";
    }
    f << "------------------------------------------------------\n";
    f << "EDUCATION\n";
    f << "------------------------------------------------------\n";
    f << r.education << "\n\n";
    f << "======================================================\n";
    f.close();
}

// ─────────────────────────────────────────────
//  SEARCH ENGINE
// ─────────────────────────────────────────────

struct SearchResult {
    int id;
    std::string filename;
    std::string name;
    std::string email;
    std::string phone;
    std::string location;
    int yearsExp;
    std::vector<std::string> skills;
    int matchScore;
    std::vector<std::string> matchedTerms;
};

std::vector<SearchResult> searchResumes(
    const std::vector<Resume>& resumes,
    const std::string& query)
{
    std::vector<SearchResult> results;

    // Parse query into tokens
    std::vector<std::string> tokens;
    std::istringstream iss(query);
    std::string token;
    while (iss >> token) {
        tokens.push_back(toLower(trim(token)));
    }
    if (tokens.empty()) return results;

    for (const auto& r : resumes) {
        int score = 0;
        std::vector<std::string> matched;

        for (const auto& tok : tokens) {
            // Check name
            if (toLower(r.name).find(tok) != std::string::npos) {
                score += 1;
                matched.push_back("name");
            }
            // Check skills (highest weight)
            for (const auto& sk : r.skills) {
                if (toLower(sk).find(tok) != std::string::npos) {
                    score += 5;
                    if (std::find(matched.begin(), matched.end(), sk) == matched.end())
                        matched.push_back(sk);
                }
            }
            // Check summary
            if (toLower(r.summary).find(tok) != std::string::npos) {
                score += 2;
                matched.push_back("summary");
            }
            // Check experience roles
            for (const auto& we : r.experience) {
                if (toLower(we.role).find(tok) != std::string::npos) {
                    score += 4;
                    matched.push_back(we.role);
                }
                if (toLower(we.description).find(tok) != std::string::npos) {
                    score += 1;
                }
            }
            // Check location
            if (toLower(r.location).find(tok) != std::string::npos) {
                score += 1;
                matched.push_back(r.location);
            }
        }

        if (score > 0) {
            SearchResult sr;
            sr.id          = r.id;
            sr.filename    = r.filename;
            sr.name        = r.name;
            sr.email       = r.email;
            sr.phone       = r.phone;
            sr.location    = r.location;
            sr.yearsExp    = r.yearsExperience;
            sr.skills      = r.skills;
            sr.matchScore  = score;
            sr.matchedTerms = matched;
            results.push_back(sr);
        }
    }

    // Sort by score descending
    std::sort(results.begin(), results.end(),
        [](const SearchResult& a, const SearchResult& b){ return a.matchScore > b.matchScore; });

    return results;
}

// ─────────────────────────────────────────────
//  EXPORT JSON FOR DASHBOARD
// ─────────────────────────────────────────────

void exportResumeDataJSON(const std::vector<Resume>& resumes, const std::string& outFile) {
    std::ofstream f(outFile);
    f << "[\n";
    for (int i = 0; i < (int)resumes.size(); i++) {
        const auto& r = resumes[i];
        f << "  {\n";
        f << "    \"id\": " << r.id << ",\n";
        f << "    \"filename\": \"" << r.filename << "\",\n";
        f << "    \"name\": \"" << r.name << "\",\n";
        f << "    \"email\": \"" << r.email << "\",\n";
        f << "    \"phone\": \"" << r.phone << "\",\n";
        f << "    \"location\": \"" << r.location << "\",\n";
        f << "    \"yearsExp\": " << r.yearsExperience << ",\n";
        f << "    \"summary\": \"" << r.summary << "\",\n";
        f << "    \"education\": \"" << r.education << "\",\n";
        f << "    \"skills\": [";
        for (int j = 0; j < (int)r.skills.size(); j++) {
            f << "\"" << r.skills[j] << "\"";
            if (j < (int)r.skills.size()-1) f << ",";
        }
        f << "],\n";
        f << "    \"experience\": [";
        for (int j = 0; j < (int)r.experience.size(); j++) {
            const auto& we = r.experience[j];
            f << "{\"role\":\"" << we.role << "\","
              << "\"company\":\"" << we.company << "\","
              << "\"duration\":\"" << we.duration << "\","
              << "\"description\":\"" << we.description << "\"}";
            if (j < (int)r.experience.size()-1) f << ",";
        }
        f << "]\n";
        f << "  }";
        if (i < (int)resumes.size()-1) f << ",";
        f << "\n";
    }
    f << "]\n";
    f.close();
}

// ─────────────────────────────────────────────
//  INTERACTIVE CLI
// ─────────────────────────────────────────────

void printSearchResults(const std::vector<SearchResult>& results) {
    if (results.empty()) {
        std::cout << "\n  No resumes found matching your query.\n\n";
        return;
    }
    std::cout << "\n  ┌─────────────────────────────────────────────────────────────────────────┐\n";
    std::cout << "  │  Found " << std::setw(3) << results.size() << " resume(s)";
    std::cout << std::string(59, ' ') << "│\n";
    std::cout << "  └─────────────────────────────────────────────────────────────────────────┘\n\n";

    for (int i = 0; i < (int)results.size() && i < 20; i++) {
        const auto& r = results[i];
        std::cout << "  [" << std::setw(3) << (i+1) << "]  " << r.name << "\n";
        std::cout << "        File      : " << r.filename << "\n";
        std::cout << "        Email     : " << r.email << "\n";
        std::cout << "        Phone     : " << r.phone << "\n";
        std::cout << "        Location  : " << r.location << "\n";
        std::cout << "        Exp       : " << r.yearsExp << " years\n";
        std::cout << "        Score     : " << r.matchScore << "\n";
        std::cout << "        Skills    : ";
        for (int j = 0; j < std::min(5,(int)r.skills.size()); j++) {
            if (j > 0) std::cout << ", ";
            std::cout << r.skills[j];
        }
        std::cout << "\n\n";
    }
    if ((int)results.size() > 20)
        std::cout << "  ... and " << (results.size()-20) << " more. Open the HTML dashboard for full results.\n\n";
}

// ─────────────────────────────────────────────
//  MAIN
// ─────────────────────────────────────────────

int main() {
    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════════════════════════╗\n";
    std::cout << "  ║          RESUME SEARCH SYSTEM  v1.0                  ║\n";
    std::cout << "  ║          C++ Backend Engine                          ║\n";
    std::cout << "  ╚══════════════════════════════════════════════════════╝\n\n";

    // Generate 100 resumes
    std::cout << "  [1/3] Generating 100 resumes...\n";
    std::vector<Resume> resumes;
    for (int i = 1; i <= 100; i++) {
        resumes.push_back(generateResume(i));
    }

    // Write resume files
    std::cout << "  [2/3] Writing resume files to ./resumes/ ...\n";
    fs::create_directories("resumes");
    for (const auto& r : resumes) {
        writeResumeFile(r, "resumes");
    }

    // Export JSON
    std::cout << "  [3/3] Exporting resume_data.json for dashboard...\n";
    exportResumeDataJSON(resumes, "resume_data.json");

    std::cout << "\n  ✓ Done! 100 resumes generated in ./resumes/\n";
    std::cout << "  ✓ resume_data.json exported for the HTML dashboard\n\n";

    // Interactive CLI search
    std::cout << "  ─────────────────────────────────────────────────────\n";
    std::cout << "  SEARCH MODE  (type 'quit' to exit)\n";
    std::cout << "  Examples: 'python developer', 'react', 'data scientist'\n";
    std::cout << "  ─────────────────────────────────────────────────────\n\n";

    std::string query;
    while (true) {
        std::cout << "  Search> ";
        std::getline(std::cin, query);
        query = trim(query);
        if (query == "quit" || query == "exit" || query == "q") break;
        if (query.empty()) continue;
        auto results = searchResumes(resumes, query);
        printSearchResults(results);
    }

    std::cout << "\n  Goodbye!\n\n";
    return 0;
}
